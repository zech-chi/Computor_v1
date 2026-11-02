#include "../include/Utils.hpp"
#include "../include/Polynomial.hpp"
#include "../include/Options.hpp"
#include "../include/parsing.hpp"

using namespace std;


void interactive_mode(const Options& options) {
    string equation;

    while (cout << BOLD << YELLOW << "computor--> " << RESET && getline(cin, equation)) {
        if (equation == "exit")
            break;
        try {
            Parsing parser;
            vector<Monomial> monomials = parser.parse(equation);
            Polynomial polynomial(monomials, options);
            polynomial.solve();
        } catch (const invalid_argument& e) {
            cerr << RED << e.what() << RESET << endl;
        }
    }
}

int main(int ac, char **av) {
    try {
        Options options = Options::parse(ac, av);

        if (options.help) {
            cout << YELLOW << Options::usage() << RESET << endl;
            return 0;
        }

        string equation;

        if (options.equation.has_value()) {
            equation = *options.equation;
        } else {
            // read from stdin when no argument is provided
            if (!getline(cin, equation)) {
                cerr << RED << "Failed to read an equation." << RESET << endl;
                return 1;
            }
        }

        Parsing parser;
        vector<Monomial> monomials = parser.parse(equation);

        Polynomial polynomial(monomials, options);
        polynomial.solve();

        // interactive mode (-i)
        if (options.interactive)
            interactive_mode(options);

    } catch (const invalid_argument& e) {
        cerr << RED << e.what() << RESET << endl;
        return 1;
    }

    return 0;
}
