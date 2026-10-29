#include "../include/Colors.hpp"
#include "../include/Utils.hpp"
#include <optional>
#include "../include/Options.hpp"
#include "../include/parsing.hpp"
#include <limits>

void display_args_error() {
    cerr << RED << BOLD << "Error: Invalid argument! " << RESET << endl;
    cerr << BOLD << CYAN << "Usage: ./computor [polynomial]" << RESET << endl;
}

void display_options(const Options& options) {
    cout << BOLD << CYAN << "Options" << RESET << '\n';
    const char* names[] = {"verbose", "fractions", "radicals", "interactive", "help"};
    const bool values[] = {options.verbose, options.fractions, options.radicals,
                           options.interactive, options.help};

    for (int i = 0; i < 5; ++i) {
        cout << CYAN << "  " << names[i] << ": " << RESET
             << (values[i] ? GREEN : RED) << (values[i] ? "true" : "false")
             << RESET << '\n';
    }
    cout << CYAN << "  equation: " << RESET << YELLOW
         << (options.equation ? *options.equation : "(not provided)")
         << RESET << '\n';
}

void display_monomials(const vector<Monomial>& monomials) {
    cout << BOLD << CYAN << "Monomials (" << monomials.size() << ")"
         << RESET << '\n';

    if (monomials.empty()) {
        cout << YELLOW << "  (empty)" << RESET << '\n';
        return;
    }

    for (size_t i = 0; i < monomials.size(); ++i) {
        const Monomial& monomial = monomials[i];

        // Use a local stream to preserve precision without changing cout's settings.
        ostringstream coefficient;
        coefficient.precision(12);
        coefficient << monomial.coefficient;

        cout << CYAN << "  [" << i << "] " << RESET
             << (monomial.coefficient < 0 ? RED : GREEN)
             << coefficient.str() << RESET
             << " * " << MAGENTA << "X^" << monomial.exponent << RESET
             << "  (coefficient: " << YELLOW << coefficient.str() << RESET
             << ", exponent: " << YELLOW << monomial.exponent << RESET
             << ")\n";
    }
}
