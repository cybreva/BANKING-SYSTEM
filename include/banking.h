#pragma once

#include <string>
#include <vector>

#include "client.h"

bool login(
    const std::vector<Client>& clients,
    int account_number,
    const std::string& pin,
    Client& out_client);

int check_balance(const Client& client);

bool deposit(std::vector<Client>& clients, int account_number, int amount);

bool withdraw(std::vector<Client>& clients, int account_number, int amount);

bool transfer(
    std::vector<Client>& clients,
    int sender_account,
    int recipient_account,
    int amount);

bool change_pin(
    std::vector<Client>& clients,
    int account_number,
    const std::string& old_pin,
    const std::string& new_pin);

bool create_client(
    std::vector<Client>& clients,
    const std::string& name,
    const std::string& pin,
    int initial_balance,
    Client& out_client);

bool delete_client(std::vector<Client>& clients, int account_number);

bool find_client(
    const std::vector<Client>& clients,
    int account_number,
    Client& out_client);

bool update_client_name(
    std::vector<Client>& clients,
    int account_number,
    const std::string& new_name);

bool update_client_balance(
    std::vector<Client>& clients,
    int account_number,
    int new_balance);

bool reset_client_pin(
    std::vector<Client>& clients,
    int account_number,
    const std::string& new_pin);