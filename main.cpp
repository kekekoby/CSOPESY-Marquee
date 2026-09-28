#include <atomic>
#include <cctype>
#include <chrono>
#include <conio.h>
#include <iostream>
#include <mutex>
#include <queue>
#include <string>
#include <thread>
#include <vector>

constexpr int POLL_RATE = 10;
// experiment with diff poll rates (ms)

/* common monitor refresh rates
    30 hz = 33 ms
    60 hz = 16 ms 
    144 hz = 7 ms
*/
const std::string PROMPT = "\nCommand> ";
// check if we can use globals

void showPrompt(const std::string *inputBuffer, std::mutex *printMutex) {
    std::lock_guard<std::mutex> lock(*printMutex);
    std::cout << PROMPT << *inputBuffer << std::flush;
}

// stores the command outputs and prints it as soon as it can
void setStatus(const std::string &text, std::string *statusLine, std::atomic<bool> *marqueeRunning,
               const std::string *inputBuffer, std::mutex *printMutex) {
    std::lock_guard<std::mutex> lock(*printMutex);
    *statusLine = text;
    while (!statusLine->empty() && statusLine->back() == '\n')
        statusLine->pop_back();

    if (!*marqueeRunning) {
        std::cout << "\r\033[J" << *statusLine << "\n" << PROMPT << *inputBuffer << std::flush;
    }
}

bool popCommand(std::queue<std::string> &q, std::mutex &m, std::string &out) {
    std::lock_guard<std::mutex> lock(m);
    if (q.empty())
        return false;
    out = q.front();
    q.pop();
    return true;
}

void updateMarquee(std::string newText, std::string *marquee, std::mutex *marqueeMutex) {
    std::lock_guard<std::mutex> lock(*marqueeMutex);
    *marquee = newText;
}

void marqueeLoop(std::atomic<bool> *marqueeRunning, std::atomic<int> *refreshSpeedMs,
                 std::string *marquee, std::mutex *marqueeMutex, std::mutex *printMutex,
                 std::atomic<bool> *exitFlag, std::string *inputBuffer, std::string *statusLine) {
    int position = 0;

    const std::string CLEAR_SCREEN = "\033[2J\033[H";
    // ascii black magic character to clear the screen

    while (!*exitFlag) {

        if (*marqueeRunning) {
            std::lock_guard<std::mutex> printLock(*printMutex);
            std::string textToShow;
            { // keeping this as a {} so that the mutex lock is only during the marquee content retrieval
                std::lock_guard<std::mutex> lock(*marqueeMutex);
                textToShow = *marquee;
            }

            if (!textToShow.empty()) {
                position %= (int)textToShow.size();
                std::string rotated =
                    textToShow.substr(position) + " " + textToShow.substr(0, position);

                std::cout << CLEAR_SCREEN << rotated << "\n"
                          << PROMPT << *inputBuffer << "\0337" // save cursor pos
                          << "\n"
                          << *statusLine // print command output
                          << "\0338"     // restore cursor pos
                          << std::flush;

                position = (position + 1) % textToShow.size();
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(*refreshSpeedMs));
    }
}

void inputLoop(std::string *inputBuffer, std::queue<std::string> *commandQueue,
               std::mutex *queueMutex, std::mutex *printMutex, std::atomic<bool> *exitFlag) {

    while (!*exitFlag) {
        while (_kbhit()) {
            int ch = _getch();

            std::lock_guard<std::mutex> printLock(*printMutex);

            if (ch == 0 || ch == 224) // for arrow / function keys you need to call getch twice
            {
                _getch();
            } else if (ch == '\r') {
                std::cout << "\n" << std::flush;
                {
                    std::lock_guard<std::mutex> qLock(*queueMutex);
                    commandQueue->push(*inputBuffer);
                }
                inputBuffer->clear();
            } else if (ch == '\b') {
                if (!inputBuffer->empty()) {
                    inputBuffer->pop_back();
                    std::cout << "\b \b" << std::flush;
                }
            } else if (std::isprint(ch)) {
                *inputBuffer += (char)ch;
                std::cout << (char)ch << std::flush;
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(POLL_RATE));
    }
}

int main() {

    std::vector<std::string> developers = {"Hizon, Allen", "Infante, Charles", "Luna, Jacoba",
                                           "Marquez, Miguel"};
    std::vector<std::string> commands = {
        "help - displays the commands and its description",
        "start_marquee - starts the marquee \"animation\"",
        "stop_marquee - stops the marquee \"animation\"",
        "set_text - accepts a text input and displays it as a marquee",
        "set_speed - sets the marquee animation refresh in milliseconds",
        "exit - terminates the console"};

    // greet from here
    std::cout << "Welcome to CSOPESY!" << "\n\n";

    std::cout << "Group developer:" << '\n';
    for (std::string dev : developers) {
        std::cout << dev << '\n';
    }
    std::cout << '\n';

    std::cout << "Version date: 2026-09-18" << '\n';
    // greet until here

    // input loop from here
    std::string input;
    std::string setTextParameter = "none given yet";
    int unvalidatedSpeed = 0;
    std::atomic<bool> exitFlag(false);

    // state variables
    std::mutex marqueeMutex;
    std::mutex printMutex;
    std::mutex queueMutex;
    std::string inputBuffer;
    std::string statusLine;
    std::queue<std::string> commandQueue;
    std::string marquee = "not set yet";
    std::atomic<bool> marqueeRunning = false;
    std::atomic<int> refreshSpeed = 1000; // ms

    // string outputs
    const std::string INVALID = "Error: Command detected invalid!\n";
    const std::string NO_SPACE = "Error: Space expected after command!\n";
    const std::string NO_TEXT = "Error: Input expected for this command!\n";
    const std::string TOO_BIG = "Error: Number is too big!\n";
    const std::string NOT_POSITIVE = "Error: Input must be a proper non-negative number.\n";

    auto report = [&](const std::string &msg) {
        setStatus(msg, &statusLine, &marqueeRunning, &inputBuffer, &printMutex);
    };

    // le thread begin
    std::thread marqueeThread(marqueeLoop, &marqueeRunning, &refreshSpeed, &marquee, &marqueeMutex,
                              &printMutex, &exitFlag, &inputBuffer, &statusLine);
    std::thread inputThread(inputLoop, &inputBuffer, &commandQueue, &queueMutex, &printMutex,
                            &exitFlag);
    showPrompt(&inputBuffer, &printMutex);

    do {
        if (!popCommand(commandQueue, queueMutex, input)) {
            std::this_thread::sleep_for(std::chrono::milliseconds(POLL_RATE));
            continue;
        }

        if (input == "help") {
            std::string all;
            for (const auto &c : commands)
                all += c + "\n";
            report(all);
        }

        else if (input == "start_marquee") {
            marqueeRunning = true;
            report("Marquee started.");
        }

        else if (input == "stop_marquee") {
            marqueeRunning = false;
            report("Marquee stopped.");
        }

        else if (input.substr(0, 9) == "set_speed") {
            if (input.size() > 9 && input[9] == ' ') {
                if (input.size() > 10) {
                    std::string speedParameter = input.substr(10);
                    size_t nonNumIndex;

                    try {
                        unvalidatedSpeed = std::stoi(speedParameter, &nonNumIndex);

                        if (nonNumIndex != speedParameter.size()) {
                            report(INVALID);
                        } else if (unvalidatedSpeed <= 0) {
                            report(NOT_POSITIVE);
                        } else {
                            refreshSpeed = unvalidatedSpeed;
                            report("Marquee speed set to: " + std::to_string(refreshSpeed));
                        }
                    } catch (const std::invalid_argument &) {
                        report(INVALID);
                    } catch (const std::out_of_range &) {
                        report(TOO_BIG);
                    }
                } else {
                    report(NO_TEXT);
                }
            } else {
                report(NO_SPACE);
            }
        }

        else if (input.substr(0, 8) == "set_text") {
            if (input.size() > 8 && input[8] == ' ') {
                if (input.size() > 9) {
                    setTextParameter = input.substr(9);
                    updateMarquee(setTextParameter, &marquee, &marqueeMutex);
                    report("Text saved for marquee: " + setTextParameter + "\n");
                } else {
                    report(NO_TEXT);
                }
            } else {
                report(NO_SPACE);
            }
        }

        else if (input == "exit") {
            exitFlag = true;
        }

        else {
            report(INVALID);
        }

    } while (!exitFlag);
    // input loop until here

    marqueeThread.join(); // waits until marquee thread finishes
    inputThread.join();

    // termination from here
    std::cout << "\r\033[J" << "Terminating console..." << std::flush;
    // termination until here
}