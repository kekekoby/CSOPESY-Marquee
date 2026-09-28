#include <atomic>
#include <cctype>
#include <chrono>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>
#include <csignal>
#endif

#include <iostream>
#include <mutex>
#include <queue>
#include <string>
#include <thread>
#include <vector>

#include <algorithm>
#include <fstream>

#ifdef _WIN32
inline bool kbhit_() { return _kbhit(); }
inline int getch_() { return _getch(); }

struct Terminal {
    Terminal() {
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode = 0;
        if (GetConsoleMode(h, &mode))
            SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
};
#else
static termios g_orig;

inline bool kbhit_() {
    timeval tv{0, 0};
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    return select(STDIN_FILENO + 1, &fds, nullptr, nullptr, &tv) > 0;
}

inline int getch_() {
    unsigned char c;
    return read(STDIN_FILENO, &c, 1) == 1 ? c : -1;
}

struct Terminal {
    Terminal() {
        tcgetattr(STDIN_FILENO, &g_orig);
        termios raw = g_orig;
        raw.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    }
    ~Terminal() { tcsetattr(STDIN_FILENO, TCSANOW, &g_orig); }
};
#endif

constexpr int DEFAULT_POLL_RATE = 10; // if config.txt is missing or invalid

// reads config.txt. accepts either "POLL_RATE=10" or just "10"
int loadPollRate(const std::string &path, int defaultValue) {
    std::ifstream file(path);
    if (!file)
        return defaultValue;

    std::string line;
    while (std::getline(file, line)) {
        line.erase(std::remove_if(line.begin(), line.end(),
                                  [](unsigned char c) { return std::isspace(c); }),
                   line.end());
        if (line.empty() || line[0] == '#')
            continue;

        size_t eq = line.find('=');
        if (eq != std::string::npos) {
            if (line.substr(0, eq) != "POLL_RATE")
                continue;
            line = line.substr(eq + 1);
        }

        try {
            size_t idx;
            int value = std::stoi(line, &idx);
            if (idx == line.size() && value > 0)
                return value;
        } catch (...) {
        }
        return defaultValue;
    }
    return defaultValue;
}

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
                 std::atomic<bool> *exitFlag, std::string *inputBuffer, std::string *statusLine,
                 const std::string *greeting) {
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

                std::cout << CLEAR_SCREEN << *greeting << "\n\n" << rotated << "\n\n"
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
               std::mutex *queueMutex, std::mutex *printMutex, std::atomic<bool> *exitFlag,
               int pollRate) {

    while (!*exitFlag) {
        while (kbhit_()) {
            int ch = getch_();
            if (ch == -1) break;

            std::lock_guard<std::mutex> printLock(*printMutex);

        #ifdef _WIN32
            if (ch == 0 || ch == 224) {
                getch_();
                continue;
            }
        #else
            if (ch == 27) { // arrow keys arrive as ESC [ A, so swallow the rest
                while (kbhit_()) getch_();
                continue;
            }
        #endif

            if (ch == '\r' || ch == '\n') {
                std::cout << "\n" << std::flush;
                {
                    std::lock_guard<std::mutex> qLock(*queueMutex);
                    commandQueue->push(*inputBuffer);
                }
                inputBuffer->clear();
            } else if (ch == '\b' || ch == 127) { // 127 is Backspace on Linux
                if (!inputBuffer->empty()) {
                    inputBuffer->pop_back();
                    std::cout << "\b \b" << std::flush;
                }
            } else if (std::isprint(ch)) {
                *inputBuffer += (char)ch;
                std::cout << (char)ch << std::flush;
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(pollRate));
    }
}

#ifndef _WIN32
void onSigint(int) {
    std::signal(SIGINT, onSigint);
    tcsetattr(STDIN_FILENO, TCSANOW, &g_orig);
    _exit(0);
}
#endif

int main() {
    Terminal terminal; // sets raw mode on Linux, enables ANSI on Windows
    #ifndef _WIN32
        std::signal(SIGINT, onSigint);
    #endif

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
    std::string greeting = "Welcome to CSOPESY!\n\nGroup developer:\n";
    for (const std::string &dev : developers)
        greeting += dev + "\n";
    greeting += "\nVersion date: 2026-09-28\n";

    std::cout << greeting;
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

    const int pollRate = loadPollRate("config.txt", DEFAULT_POLL_RATE);

    // le thread begin
    std::thread marqueeThread(marqueeLoop, &marqueeRunning, &refreshSpeed, &marquee, &marqueeMutex,
                              &printMutex, &exitFlag, &inputBuffer, &statusLine, &greeting);
    std::thread inputThread(inputLoop, &inputBuffer, &commandQueue, &queueMutex, &printMutex,
                        &exitFlag, pollRate);
    showPrompt(&inputBuffer, &printMutex);

    do {
        if (!popCommand(commandQueue, queueMutex, input)) {
            std::this_thread::sleep_for(std::chrono::milliseconds(pollRate));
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