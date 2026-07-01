#pragma once

#include <string>
#include <vector>

#include "client.h"
#include "banker.h"

bool authenticate_customer(
    const std::vector<Client>& clients,
    int account_number,
    const std::string& pin,
    Client& out_client);

bool authenticate_banker(
    const std::vector<Banker>& bankers,
    int banker_id,
    const std::string& password,
    Banker& out_banker);

const int MAX_LOGIN_ATTEMPTS = 3;
