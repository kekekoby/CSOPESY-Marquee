#include <iostream>
#include <string>
#include <vector>

void displayCommands(std::vector<std::string> commands)
{
    for (std::string command : commands)
    {
        std::cout << command << '\n';
    }
}

void updateMarquee(std::string newText, std::string* marquee)
{
    std::cout << "Text saved for marquee: " << newText << '\n';
    *marquee = newText;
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
    std::string marquee = "not set yet";
    std::string setTextParameter = "none given yet";
    int spaceIndex = -1;
    bool exitFlag = true;

    // state variables
    bool marqueeRunning = false;
    int refreshSpeed = 1000; // ms

    // string outputs
    const std::string PROMPT = "\nCommand> ";
    const std::string INVALID = "Error: Command detected invalid!\n";
    const std::string NO_SPACE = "Error: Space expected after command!\n";
    const std::string NO_TEXT = "Error: Input expected for this command!\n";

    do
    {
        std::cout << PROMPT;
        std::getline(std::cin, input);

        spaceIndex = input.find(' '); // somewhat unsure what this is for 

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

        else if (input.substr(0,9) == "set_speed"){
            if (input.size() > 9 && input[9] == ' ')
            {
                if (input.size > 10)
                {
                    std:string speedParameter = input.substr(10);
                    bool isNumber = true; // TODO: check if inpt is num

                    if (isNumber)
                    {
                        refreshSpeed = std::stoi(speedParameter);
                        std::cout << "Marquee speed set to: " << refreshSpeed << "ms\n";
                    }

                    else 
                    {
                        std::cout << "Error: Input must be a proper non-negative number.";
                    }
                }
                else
                {
                    std::cout << NO_TEXT;
                }
            }
            else
            {
                std::cout << NO_TEXT;
            }
        }

        else if (input.substr(0, 8) == "set_text")
        {
            if (input.size() > 8 && input[8] == ' ')
            {
                if (input.size() > 9)
                {
                    setTextParameter = input.substr(9);
                    updateMarquee(setTextParameter, &marquee);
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

    // termination from here
    std::cout << "Terminating console...";
    // termination until here
}