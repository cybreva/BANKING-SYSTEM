#pragma once

#include <string>

void save_transaction(
    int account_number,
    const std::string& type,
    int amount);

void show_history(int account_number);