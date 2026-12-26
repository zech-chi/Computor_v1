#include "../include/Utils.hpp"
#include "../include/Polynomial.hpp"
#include "../include/parsing.hpp"

using namespace std;


int main(int ac, char **av) {
    if (ac > 2) {
        cerr << "Usage: ./computor [\"equation\"]" << endl;
        return 1;
    }

    try {
        string equation;

        if (ac == 2) {
            equation = av[1];
        } else {
            // Mandatory: read from stdin when no argument is provided.
            if (!getline(cin, equation)) {
                cerr << "Failed to read an equation." << endl;
                return 1;
            }
        }

        Parsing parser;
        vector<Monomial> monomials = parser.parse(equation);

        Polynomial polynomial(monomials);
        polynomial.solve();
    } catch (const invalid_argument& e) {
        cerr << e.what() << endl;
        return 1;
    }

    return 0;
}
