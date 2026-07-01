#pragma once

#include <vector>

#include "client.h"
#include "banker.h"

std::vector<Client> load_clients();

void save_clients(const std::vector<Client>& clients);

std::vector<Banker> load_bankers();

void save_bankers(const std::vector<Banker>& bankers);