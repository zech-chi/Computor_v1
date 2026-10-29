#include "../include/Polynomial.hpp"

Polynomial::Polynomial(const vector<Monomial>& monomials,
                       const Options& options)
    : monomials(monomials), options(options)
{
    for (const Monomial& term : monomials) {
        poly[term.exponent] += term.coefficient;
    }
}


void Polynomial::display_reduced_form() const {
    // if verbose enabled display clarification
    if (options.verbose) {
        cout << GREEN
             << "After moving all terms to the left and combining like terms:"
             << RESET << '\n';
    }
    
    cout << BOLD << CYAN << "Reduced form: " << RESET;

    if (poly.empty()) {
        cout << BOLD << CYAN << "0 * X^0 = 0" << RESET << endl;
        return;
    }


    bool mono_displayed = false;

    for (auto it = poly.rbegin(); it != poly.rend(); ++it) {
        int exponent = it->first;
        double coefficient = it-> second;

        // no need to display things with coefficient = 0
        if (coefficient == 0) {
            continue;
        }

        if (!mono_displayed) {
            if (coefficient < 0)
                cout << "-";
        } else {
            cout << (coefficient < 0 ? " - " : " + ");
        }

        if (coefficient < 0) {
            coefficient *= -1;
        }

        cout << coefficient;

        cout << " * X^" << exponent;

        mono_displayed = true;
    }

    if (!mono_displayed) {
        cout << "0";
    }

    cout << " = 0" << endl;
}

int Polynomial::get_degree() const {
    if (poly.empty())
        return -1;

    return poly.rbegin()->first;
}


void Polynomial::solve() {
    // remove mono with 0 coefficient
    for (auto it = poly.begin(); it != poly.end(); ) {
        if (it->second == 0)
            it = poly.erase(it);
        else
            ++it;
    }

    display_reduced_form();


    int degree = get_degree();

    // you need to come back to this case displaying 0 = 0 ain't help seeing it clear
    if (degree == -1) {
        cout << BOLD << CYAN << "Any real number is a solution." << RESET << endl;
        return;
    }

    if (degree == 0) {
        cout << BOLD << CYAN << "No solution." << RESET << endl;
        return;
    }

    // display polynom degree
    cout << BOLD << CYAN << "Polynomial degree: " << RESET;
    cout << degree << endl;

    if (degree > 2) {
        cout << BOLD << CYAN << "The polynomial degree is strictly greater than 2, I can't solve." << RESET << endl;
        return;
    }

    cout << "to continue" << endl;
}