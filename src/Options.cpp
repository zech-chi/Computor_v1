#include "../include/Options.hpp"

Options Options::parse(int argc, char** argv)
{
    (void)argc; // to remove
    (void)argv; // to remove
    Options options;

    // throw std::invalid_argument("Invalid argument!"); // to remove

    options.verbose = false;
    options.fractions = false;
    options.radicals = false;
    options.interactive = false;
    options.help = false;
    // options.equation = "10 * X^0 = 15 * X^0";
    // options.equation = "4 * X^1 = 0";
    // options.equation = "6 * X^0 = 6 * X^0";
    options.equation = "1 * X^0 + 2 * X^1 + 5 * X^2 = 0";
    // options.equation =  "8 * X^0 - 6 * X^1 + 0 * X^2 - 5.6 * X^3 = 3 * X^0";
    return options;
}

string Options::usage()
{
    return
        "Usage: ./computor [options] [\"equation\"]\n"
        "Solve polynomial equations of degree 2 or less.\n"
        "Without an equation, read one from standard input.\n"
        "\n"
        "Options:\n"
        "  -v  Show intermediate calculation steps\n"
        "  -f  Display rational solutions as simplified fractions\n"
        "  -r  Display exact square-root expressions\n"
        "  -i  Interactive mode; type 'exit' to quit\n"
        "  -h  Show this help message\n"
        "\n"
        "Example:\n"
        "  ./computor -v \"X^2 - 4 = 0\"\n";
}