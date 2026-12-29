#pragma once

#include "my_options_CLI.hpp"
#include "my_error_list.hpp"

#include <string>

int opt_parsing(int argc, char *argv[], Options &opt);
int checking_required_args(const Options &opt);
int calling_processing_function(Options &opt);
void error_handling(std::string &error_message, int return_code);
