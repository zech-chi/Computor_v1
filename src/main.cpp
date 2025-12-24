#include <iostream>
#include "../include/Utils.hpp"
#include "../include/Polynomial.hpp"

using namespace std;

int main(int ac, char **av) {
    if (ac != 2) {
        display_args_error();
        return 1;
    }

    try {
        Polynomial polynom{ av[1] };
        polynom.parse();
        // polynom.info();
        // polynom.reduce();
        // polynom.solve();
    } catch (const std::exception& e) {
        cerr << BOLD << RED << "Exception: " << e.what() << RESET << endl;
    }

    return 0;
}
