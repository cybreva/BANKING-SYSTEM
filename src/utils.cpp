#include "../include/utils.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>

void show_welcome_screen()
{
    std::cout << "====================================\n";
    std::cout << "        BANK MANAGEMENT SYSTEM      \n";
    std::cout << "====================================\n";
}

int show_main_menu()
{
    std::cout << "\nMain Menu\n";
    std::cout << "1. Banker Login\n";
    std::cout << "2. Customer Login\n";
    std::cout << "3. Exit\n";
    std::cout << "------------------------------------\n";
    return read_int("Choose an option: ", 1, 3);
}

int read_int(const std::string& prompt, int min_value, int max_value)
{
    while (true)
    {
        std::cout << prompt;
        std::string input;
        std::getline(std::cin, input);

        try
        {
            const int value = std::stoi(input);
            if (value >= min_value && value <= max_value)
            {
                return value;
            }
        }
        catch (const std::exception&)
        {
        }

        std::cout << "Invalid input. Please try again.\n";
    }
}

std::string read_string(const std::string& prompt)
{
    std::cout << prompt;
    std::string input;
    std::getline(std::cin, input);
    return input;
}

std::string read_pin(const std::string& prompt)
{
    while (true)
    {
        std::string pin = read_string(prompt);
        if (pin.size() == 4 && std::all_of(pin.begin(), pin.end(), [](unsigned char ch) {
                return std::isdigit(ch) != 0;
            }))
        {
            return pin;
        }

        std::cout << "PIN must be exactly 4 digits.\n";
    }
}

bool is_valid_name(const std::string& name)
{
    if (name.empty() || name.find(',') != std::string::npos)
    {
        return false;
    }

    return true;
}

void pause()
{
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void clear_screen()
{
    std::cout << "\033[2J\033[H";
}
