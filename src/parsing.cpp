#include "../include/parsing.hpp"

// Reads one term, a * X^p, and adds it to the list.
void Parsing::parse_term(istringstream& input, int sign, vector<Monomial>& monomials) {
    double coefficient;
    int exponent;
    char star, x, caret;

    if (!(input >> coefficient)) {
        throw invalid_argument("Invalid equation: expected a coefficient.");
    }

    // a lonely 0 is allowed, because the subject uses "... = 0". It adds nothing.
    // How we know that the 0 is alone:
    //   - input >> ws skips the spaces after the 0
    //   - peek() looks at the next character without taking it out of the input
    // If the next character is '*', it is a normal term like 0 * X^2, so we keep reading.
    // If not, it is a lonely 0.
    if (coefficient == 0 && (input >> ws).peek() != '*') {
        return;
    }

    if (!(input >> star >> x >> caret >> exponent)
        || star != '*' || x != 'X' || caret != '^' || exponent < 0) {
        throw invalid_argument("Invalid equation: every term must look like a * X^p.");
    }

    monomials.push_back(Monomial(sign * coefficient, exponent));
}

// Reads all the terms of one side. side_sign is 1 for the left side and -1 for the right side.
void Parsing::parse_side(const string& side, int side_sign, vector<Monomial>& monomials) {
    istringstream input(side);
    char sign;

    // the first term has no + or - operator before it
    parse_term(input, side_sign, monomials);

    // then every other term comes after + or -
    while (input >> sign) {
        if (sign != '+' && sign != '-') {
            throw invalid_argument("Invalid equation: expected + or - between terms.");
        }

        parse_term(input, (sign == '-') ? -side_sign : side_sign, monomials);
    }
}

vector<Monomial> Parsing::parse(const string& equation) {
    vector<Monomial> monomials;
    size_t equal_pos = equation.find('=');

    if (equal_pos == string::npos) {
        throw invalid_argument("Invalid equation: missing '='.");
    }

    parse_side(equation.substr(0, equal_pos), 1, monomials);
    parse_side(equation.substr(equal_pos + 1), -1, monomials);

    return monomials;
}
