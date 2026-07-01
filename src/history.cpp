#include "../include/history.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

void save_transaction(int account_number, const std::string& type, int amount)
{
    std::ifstream check_file("data/history.csv");
    std::string first_line;
    bool has_header = false;
    if (std::getline(check_file, first_line))
    {
        has_header = (first_line == "AccountNumber,Type,Amount,DateTime");
    }
    check_file.close();

    std::ofstream file("data/history.csv", std::ios::app);
    if (!file.is_open())
    {
        std::cout << "Unable to open history file.\n";
        return;
    }

    if (!has_header && first_line.empty())
    {
        file << "AccountNumber,Type,Amount,DateTime\n";
    }

    file << account_number << ',' << type << ',' << amount << ',' << "2026-07-01 00:00:00" << '\n';
}

void show_history(int account_number)
{
    std::ifstream file("data/history.csv");
    if (!file.is_open())
    {
        std::cout << "No transaction history available.\n";
        return;
    }

    std::string line;
    bool found = false;
    std::cout << "\n========== HISTORY =========\n";
    while (std::getline(file, line))
    {
        if (line.empty() || line == "AccountNumber,Type,Amount,DateTime")
        {
            continue;
        }

        std::stringstream ss(line);
        std::string acc;
        std::string type;
        std::string amount;
        std::string date_time;

        std::getline(ss, acc, ',');
        std::getline(ss, type, ',');
        std::getline(ss, amount, ',');
        std::getline(ss, date_time, ',');

        try
        {
            if (std::stoi(acc) == account_number)
            {
                std::cout << type << " : " << amount << "\n";
                found = true;
            }
        }
        catch (const std::exception&)
        {
        }
    }

    if (!found)
    {
        std::cout << "No transaction history for this account.\n";
    }

    std::cout << "============================\n";
}
