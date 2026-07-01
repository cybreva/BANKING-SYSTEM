#include "../include/banking.h"
#include "../include/history.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>

bool login(
    const std::vector<Client>& clients,
    int account_number,
    const std::string& pin,
    Client& out_client)
{
    for (const auto& client : clients)
    {
        if (client.account_number == account_number && client.pin == pin)
        {
            out_client = client;
            return true;
        }
    }

    return false;
}

int check_balance(const Client& client)
{
    return client.balance;
}

bool deposit(std::vector<Client>& clients, int account_number, int amount)
{
    if (amount <= 0)
    {
        std::cout << "Invalid deposit amount.\n";
        return false;
    }

    for (auto& client : clients)
    {
        if (client.account_number == account_number)
        {
            client.balance += amount;
            save_transaction(account_number, "Deposit", amount);
            return true;
        }
    }

    std::cout << "Account not found.\n";
    return false;
}

bool withdraw(std::vector<Client>& clients, int account_number, int amount)
{
    if (amount <= 0)
    {
        std::cout << "Invalid withdrawal amount.\n";
        return false;
    }

    for (auto& client : clients)
    {
        if (client.account_number == account_number)
        {
            if (client.balance < amount)
            {
                std::cout << "Insufficient balance.\n";
                return false;
            }

            client.balance -= amount;
            save_transaction(account_number, "Withdraw", amount);
            return true;
        }
    }

    std::cout << "Account not found.\n";
    return false;
}

bool transfer(
    std::vector<Client>& clients,
    int sender_account,
    int recipient_account,
    int amount)
{
    if (amount <= 0)
    {
        std::cout << "Invalid transfer amount.\n";
        return false;
    }

    if (sender_account == recipient_account)
    {
        std::cout << "Cannot transfer to the same account.\n";
        return false;
    }

    auto sender_it = std::find_if(clients.begin(), clients.end(), [&](const Client& client) {
        return client.account_number == sender_account;
    });
    auto recipient_it = std::find_if(clients.begin(), clients.end(), [&](const Client& client) {
        return client.account_number == recipient_account;
    });

    if (sender_it == clients.end())
    {
        std::cout << "Sender account not found.\n";
        return false;
    }

    if (recipient_it == clients.end())
    {
        std::cout << "Recipient account not found.\n";
        return false;
    }

    if (sender_it->balance < amount)
    {
        std::cout << "Insufficient balance.\n";
        return false;
    }

    sender_it->balance -= amount;
    recipient_it->balance += amount;

    save_transaction(sender_account, "Transfer Sent", amount);
    save_transaction(recipient_account, "Transfer Received", amount);
    return true;
}

bool change_pin(
    std::vector<Client>& clients,
    int account_number,
    const std::string& old_pin,
    const std::string& new_pin)
{
    for (auto& client : clients)
    {
        if (client.account_number == account_number)
        {
            if (client.pin != old_pin)
            {
                std::cout << "Wrong PIN.\n";
                return false;
            }

            if (new_pin.size() != 4 || std::any_of(new_pin.begin(), new_pin.end(), [](unsigned char ch) {
                    return !std::isdigit(ch);
                }))
            {
                std::cout << "PIN must be exactly 4 digits.\n";
                return false;
            }

            client.pin = new_pin;
            return true;
        }
    }

    std::cout << "Account not found.\n";
    return false;
}

bool create_client(
    std::vector<Client>& clients,
    const std::string& name,
    const std::string& pin,
    int initial_balance,
    Client& out_client)
{
    if (!std::all_of(name.begin(), name.end(), [](unsigned char ch) {
            return std::isalpha(ch) || std::isspace(ch);
        }))
    {
        std::cout << "Invalid customer name.\n";
        return false;
    }

    if (pin.size() != 4 || std::any_of(pin.begin(), pin.end(), [](unsigned char ch) {
            return !std::isdigit(ch);
        }))
    {
        std::cout << "PIN must be exactly 4 digits.\n";
        return false;
    }

    int account_number = 1001;
    while (std::any_of(clients.begin(), clients.end(), [&](const Client& client) {
        return client.account_number == account_number;
    }))
    {
        ++account_number;
    }

    Client client;
    client.name = name;
    client.account_number = account_number;
    client.pin = pin;
    client.balance = initial_balance;
    clients.push_back(client);
    out_client = client;
    return true;
}

bool delete_client(std::vector<Client>& clients, int account_number)
{
    auto it = std::find_if(clients.begin(), clients.end(), [&](const Client& client) {
        return client.account_number == account_number;
    });

    if (it == clients.end())
    {
        return false;
    }

    clients.erase(it);
    return true;
}

bool find_client(
    const std::vector<Client>& clients,
    int account_number,
    Client& out_client)
{
    for (const auto& client : clients)
    {
        if (client.account_number == account_number)
        {
            out_client = client;
            return true;
        }
    }

    return false;
}

bool update_client_name(
    std::vector<Client>& clients,
    int account_number,
    const std::string& new_name)
{
    for (auto& client : clients)
    {
        if (client.account_number == account_number)
        {
            client.name = new_name;
            return true;
        }
    }

    return false;
}

bool update_client_balance(
    std::vector<Client>& clients,
    int account_number,
    int new_balance)
{
    for (auto& client : clients)
    {
        if (client.account_number == account_number)
        {
            client.balance = new_balance;
            return true;
        }
    }

    return false;
}

bool reset_client_pin(
    std::vector<Client>& clients,
    int account_number,
    const std::string& new_pin)
{
    for (auto& client : clients)
    {
        if (client.account_number == account_number)
        {
            if (new_pin.size() != 4 || std::any_of(new_pin.begin(), new_pin.end(), [](unsigned char ch) {
                    return !std::isdigit(ch);
                }))
            {
                std::cout << "PIN must be exactly 4 digits.\n";
                return false;
            }

            client.pin = new_pin;
            return true;
        }
    }

    return false;
}