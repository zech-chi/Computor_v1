#include "../include/Colors.hpp"
#include "../include/Utils.hpp"

void display_args_error() {
    cerr << RED << BOLD << "Error: Invalid argument! " << RESET << endl;
    cerr << BOLD << CYAN << "Usage: ./computor [polynomial]" << RESET << endl;
}