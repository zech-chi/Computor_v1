#pragma once
#include "./Utils.hpp"

/*
    taking this example: 5 * X^0 + 4 * X^1 - 9.3 * X^2 = 1 * X^0
    it contains 4 monomials: 5 * X^0, 4 * X^1, -9.3 * X^2 and 1 * X^0

    The subject guarantees that every term respects the form a * X^p,
    so this is the only form accepted (plus a lonely 0, for "... = 0").

    1. Split the equation by '='.
    2. On each side, read the terms one by one, separated by + or -.
    3. Flip the signs of the right side, to move everything to the left.
*/

class Parsing {
    private:
        void parse_term(istringstream& input, int sign, vector<Monomial>& monomials);
        void parse_side(const string& side, int side_sign, vector<Monomial>& monomials);
    public:
        vector<Monomial> parse(const string& equation);
};
