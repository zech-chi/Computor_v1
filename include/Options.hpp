#pragma once
#include "./Utils.hpp"

// ---------------------------------------------------------------------------
// Options
//
// What the user asked for on the command line.
//
//   ./computor [-v] [-f] [-r] [-i] [-h] ["equation"]
//
//   -v  verbose: show the intermediate calculation steps
//   -f  fractions: show rational solutions as irreducible fractions
//   -r  radicals: show exact solutions with square roots 
//   -i  interactive: keep asking for equations until "exit" or Ctrl+D
//   -h  help
//
// Flags can be grouped (-vf) and placed before or after the equation.
// ---------------------------------------------------------------------------
struct Options
{
    bool verbose = false;
    bool fractions = false;
    bool radicals = false;
    bool interactive = false;
    bool help = false;
    optional<std::string> equation;  // empty when read from stdin / -i

    // Reads argv. Throws std::invalid_argument with a message on bad usage.
    static Options parse(int argc, char** argv);

    // The help text, using the program name as typed by the user.
    static string usage();
};