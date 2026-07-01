#pragma once

#include <string>

void show_welcome_screen();
int show_main_menu();
int read_int(const std::string& prompt, int min_value, int max_value);
std::string read_string(const std::string& prompt);
std::string read_pin(const std::string& prompt);
bool is_valid_name(const std::string& name);
void pause();
void clear_screen();
