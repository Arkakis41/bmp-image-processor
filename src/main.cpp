#include "main_process.hpp"

#include <iostream>
#include <string>

int main(int argc, char *argv[])
{
    Options options;

    int return_code = opt_parsing(argc, argv, options);
    if (return_code == 0) {
        return_code = calling_processing_function(options);
    }

    if (return_code != 0) {
        std::string error_message;
        error_handling(error_message, return_code);
        std::cerr << error_message;
    }

    return return_code;
}
