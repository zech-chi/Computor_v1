#include "../include/Utils.hpp"
#include "../include/Polynomial.hpp"
#include "../include/Options.hpp"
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
                cerr << RED << "Failed to read an equation." << RESET << endl;
                return 1;
            }
        }

        Options options;
        options.equation = equation;

        Parsing parser;
        vector<Monomial> monomials = parser.parse(equation);

        Polynomial polynomial(monomials, options);
        polynomial.solve();
    } catch (const invalid_argument& e) {
        cerr << RED << e.what() << RESET << endl;
        return 1;
    }

    return 0;
}


// int main(int ac, char **av) {
//     if (ac != 2) {
//         cerr << "Usage: ./computor \"equation\"" << endl;
//         return 1;
//     }

//     try {
//         Options options;
//         options.equation = string(av[1]);

//         Parsing parser;
//         vector<Monomial> monomials = parser.parse(*options.equation);

//         Polynomial polynomial(monomials, options);
//         polynomial.solve();
//     } catch (const invalid_argument& e) {
//         cerr << RED << e.what() << RESET << endl;
//         return 1;
//     }

//     return 0;
// }

// int main(int ac, char **av) {
//     Options options;
//     try {
//         // get options
//         options = Options::parse(ac, av);
//         display_options(options);
        
//         if (options.help) {
//             cout << Options::usage();
//             return 0;
//         }
        
//         // parse
//         Parsing parser;
//         vector<Monomial> monomials = parser.parse(*options.equation);
//         display_monomials(monomials);

//         // solve
//         Polynomial polymoly(monomials, options);
//         polymoly.solve();
        
//     } catch (const std::invalid_argument& e) {
//         cerr << e.what() << endl;
//         cerr << Options::usage() << endl;
//         return 1;
//     }

//     if (options.help) {
//         cout << Options::usage() << endl;
//         return 0;
//     }
    
//     return 0;
// }
