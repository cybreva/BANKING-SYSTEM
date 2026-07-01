#include "../include/authentication.h"

#include <iostream>

bool authenticate_customer(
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

bool authenticate_banker(
    const std::vector<Banker>& bankers,
    int banker_id,
    const std::string& password,
    Banker& out_banker)
{
    for (const auto& banker : bankers)
    {
        if (banker.id == banker_id && banker.password == password)
        {
            out_banker = banker;
            return true;
        }
    }

    return false;
}
