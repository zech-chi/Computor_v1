#include "../include/Options.hpp"

Options Options::parse(int argc, char** argv)
{
    Options options;

    for (int i = 1; i < argc; i++) {
        string arg = argv[i];

        if (arg == "-v")
            options.verbose = true;
        else if (arg == "-f")
            options.fractions = true;
        else if (arg == "-r")
            options.radicals = true;
        else if (arg == "-i")
            options.interactive = true;
        else if (arg == "-h")
            options.help = true;
        else if (arg.find('=') != string::npos) {
            if (options.equation.has_value())
                throw invalid_argument("Only one equation supported!");
            options.equation = arg;
        } else 
            throw invalid_argument("Unknown arg: " + arg);

    }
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
