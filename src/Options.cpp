#include "../include/Options.hpp"

Options Options::parse(int argc, char** argv)
{
    (void)argc; // to remove
    (void)argv; // to remove
    Options options;

    // throw std::invalid_argument("Invalid argument!"); // to remove

    options.verbose = true;
    options.fractions = false;
    options.radicals = false;
    options.interactive = false;
    options.help = false;
    options.equation = "10 * X^0 = 15 * X^0";
    // options.equation = "6 * X^0 = 6 * X^0";
    // options.equation = "5 * X^0 + 4 * X^1 - 9.3 * X^2 = 1 * X^0";
    // options.equation =  "8 * X^0 - 6 * X^1 + 0 * X^2 - 5.6 * X^3 = 3 * X^0";
    return options;
}

string Options::usage()
{
    return "help info to add later";
}
