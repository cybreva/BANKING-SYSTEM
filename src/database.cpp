#include "../include/database.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace
{
std::vector<std::string> split_csv_line(const std::string& line)
{
    std::vector<std::string> fields;
    std::stringstream ss(line);
    std::string field;
    while (std::getline(ss, field, ','))
    {
        fields.push_back(field);
    }
    return fields;
}
} // namespace

std::vector<Client> load_clients()
{
    std::vector<Client> clients;
    std::ifstream file("data/database_clients.csv");

    if (!file.is_open())
    {
        std::cout << "Warning: client database file is missing. A new file will be created on save.\n";
        return clients;
    }

    std::string line;
    bool header_skipped = false;
    while (std::getline(file, line))
    {
        if (!header_skipped)
        {
            header_skipped = true;
            continue;
        }

        if (line.empty())
        {
            continue;
        }

        try
        {
            auto fields = split_csv_line(line);
            if (fields.size() != 4)
            {
                std::cout << "Warning: invalid client record skipped.\n";
                continue;
            }

            Client client;
            client.name = fields[0];
            client.account_number = std::stoi(fields[1]);
            client.pin = fields[2];
            client.balance = std::stoi(fields[3]);
            clients.push_back(client);
        }
        catch (const std::exception&)
        {
            std::cout << "Warning: malformed client data skipped.\n";
        }
    }

    return clients;
}

void save_clients(const std::vector<Client>& clients)
{
    std::ofstream file("data/database_clients.csv", std::ios::trunc);
    if (!file.is_open())
    {
        std::cout << "Unable to save client database.\n";
        return;
    }

    file << "Name,AccountNumber,Pin,Balance\n";
    for (const auto& client : clients)
    {
        file << client.name << ',' << client.account_number << ',' << client.pin << ',' << client.balance << '\n';
    }
}

std::vector<Banker> load_bankers()
{
    std::vector<Banker> bankers;
    std::ifstream file("data/database_bankers.csv");

    if (!file.is_open())
    {
        std::cout << "Warning: banker database file is missing.\n";
        return bankers;
    }

    std::string line;
    bool header_skipped = false;
    while (std::getline(file, line))
    {
        if (!header_skipped)
        {
            header_skipped = true;
            continue;
        }

        if (line.empty())
        {
            continue;
        }

        try
        {
            auto fields = split_csv_line(line);
            if (fields.size() != 3)
            {
                std::cout << "Warning: invalid banker record skipped.\n";
                continue;
            }

            Banker banker;
            banker.name = fields[0];
            banker.id = std::stoi(fields[1]);
            banker.password = fields[2];
            bankers.push_back(banker);
        }
        catch (const std::exception&)
        {
            std::cout << "Warning: malformed banker data skipped.\n";
        }
    }

    return bankers;
}

void save_bankers(const std::vector<Banker>& bankers)
{
    std::ofstream file("data/database_bankers.csv", std::ios::trunc);
    if (!file.is_open())
    {
        std::cout << "Unable to save banker database.\n";
        return;
    }

    file << "Name,ID,Password\n";
    for (const auto& banker : bankers)
    {
        file << banker.name << ',' << banker.id << ',' << banker.password << '\n';
    }
}