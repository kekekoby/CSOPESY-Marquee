#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>

void displayCommands(std::vector<std::string> commands)
{
    for (std::string command : commands)
    {
        std::cout << command << '\n';
    }
}

void updateMarquee(std::string newText, std::string* marquee, std::mutex* marqueeMutex)
{
    std::cout << "Text saved for marquee: " << newText << '\n';
    std::lock_guard<std::mutex> lock(*marqueeMutex);
    *marquee = newText;
}

void marqueeLoop(std::atomic<bool>* marqueeRunning, std::atomic<int>* refreshSpeedMs,
    std::string* marquee, std::mutex* marqueeMutex, std::atomic<bool>* exitFlag)
{
    int position = 0;

    while (!(*exitFlag))
    {
        if (*marqueeRunning)
        {
            std::string textToShow;
            { // keeping this as a {} so that the mutex lock is only during the marquee content retrieval
                std::lock_guard<std::mutex> lock(*marqueeMutex);
                textToShow = *marquee;
            }

            if (!textToShow.empty())
            {
                std::string rotated = textToShow.substr(position) + " " + textToShow.substr(0, position);
                std::cout << "\r" << rotated << std::flush;

                position = (position + 1) % textToShow.size();
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(*refreshSpeedMs));
    }
}

int main (){

    std::vector<std::string> developers = {"Hizon, Allen", "Infante, Charles", "Luna, Jacoba", "Marquez, Miguel"};
    std::vector<std::string> commands = {"help - displays the commands and its description",
                                            "start_marquee - starts the marquee \"animation\"",
                                            "stop_marquee - stops the marquee \"animation\"",
                                            "set_text - accepts a text input and displays it as a marquee",
                                            "set_speed - sets the marquee animation refresh in milliseconds",
                                            "exit - terminates the console"
                                        };

    // greet from here
    std::cout << "Welcome to CSOPESY!" << "\n\n";

    std::cout << "Group developer:" << '\n';
    for (std::string dev : developers)
    {
        std::cout << dev << '\n';
    }
    std::cout << '\n';

    std::cout << "Version date: 2026-09-18" << '\n';
    // greet until here

    // input loop from here
    std::string input;
    std::string setTextParameter = "none given yet";
    int unvalidatedSpeed = 0;
    std::atomic<bool> exitFlag(true);

    // state variables
    std::mutex marqueeMutex;
    std::string marquee = "not set yet";
    std::atomic<bool> marqueeRunning = false;
    std::atomic<int> refreshSpeed = 1000; // ms

    // string outputs
    const std::string PROMPT = "\nCommand> ";
    const std::string INVALID = "Error: Command detected invalid!\n";
    const std::string NO_SPACE = "Error: Space expected after command!\n";
    const std::string NO_TEXT = "Error: Input expected for this command!\n";
    const std::string TOO_BIG = "Error: Number is too big!\n";
    const std::string NOT_POSITIVE = "Error: Input must be a proper non-negative number.\n";

    // le thread begin
    std::thread marqueeThread(marqueeLoop, &marqueeRunning, &refreshSpeed, &marquee, &marqueeMutex, &exitFlag);

    do
    {
        std::cout << PROMPT;
        std::getline(std::cin, input);

        if (input == "help")
        {
            displayCommands(commands);
        }

        else if (input == "start_marquee"){
            marqueeRunning = true;
            std::cout << "Marquee started.\n";
        }

        else if (input == "stop_marquee"){
            marqueeRunning = false;
            std::cout << "Marquee stopped.\n";
        }

        else if (input.substr(0, 9) == "set_speed"){
            if (input.size() > 9 && input[9] == ' ')
            {
                if (input.size() > 10)
                {
                    std::string speedParameter = input.substr(10);
                    size_t nonNumIndex;

                    try
                    {
                        unvalidatedSpeed = std::stoi(speedParameter, &nonNumIndex);

                        if (nonNumIndex != speedParameter.size())
                        {
                            std::cout << INVALID;
                        }
                        else if (refreshSpeed < 0)
                        {
                            std::cout << NOT_POSITIVE;
                        }
                        else
                        {
                            refreshSpeed = unvalidatedSpeed;
                            std::cout << "Marquee speed set to: " << refreshSpeed << "ms\n";
                        }   
                    }
                    catch (const std::invalid_argument&)
                    {
                        std::cout << INVALID;
                    }
                    catch (const std::out_of_range&)
                    {
                        std::cout << TOO_BIG;
                    } 
                }
                else
                {
                    std::cout << NO_TEXT;
                }
            }
            else
            {
                std::cout << NO_SPACE;
            }
        }

        else if (input.substr(0, 8) == "set_text")
        {
            if (input.size() > 8 && input[8] == ' ')
            {
                if (input.size() > 9)
                {
                    setTextParameter = input.substr(9);
                    updateMarquee(setTextParameter, &marquee, &marqueeMutex);
                }
                else
                {
                    std::cout << NO_TEXT;
                }
            }
            else
            {
                std::cout << NO_SPACE;
            }
        }

        else if (input == "exit")
        {
            exitFlag = false;
        }

        else
        {
            std::cout << INVALID;
        }

    } while (exitFlag);
    // input loop until here

    marqueeThread.join(); // waits until marquee thread finishes 

    // termination from here
    std::cout << "Terminating console...";
    // termination until here
}