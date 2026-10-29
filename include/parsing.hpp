#pragma once
#include "./Utils.hpp"

/*
    taking this example: 5 * X^0 + 4 * X^1 - 9.3 * X^2 = 1 * X^0
    it contains 4 monomials:
        5 * X^0
        4 * X^1
        -9.3 * X^2
        1 * X^0
    each monominal contains 3 parts:
        a coefficient: 5, 4, -9.3, 1
        a variable: X
        an exponent: 0, 1, 2, 0
    the equation contains 2 sides:
        left side: 5 * X^0 + 4 * X^1 - 9.3 * X^2
        right side: 1 * X^0
    
    so lets split by -, + and =, and then we can parse each monominal to get the coefficient, variable, and exponent.
    this the idea of the parsing class, it will take a string and return a vector of monomials,
    each monominal will be a struct containing the coefficient, variable, and exponent.

    I only will accept X or x as variables 

*/


class Parsing {
    private:
        string trim(const string& str);
        double parse_coefficient(const string& str);
        int parse_exponent(const string& str);
        void split_equation(string equation, string& left_side, string& right_side);
        void validate_characters(string expression);
        void parse_monomial(string monominal_str, vector<Monomial>& monomials, int sign);
        void parse_side(string side, vector<Monomial>& monomials, int sign);
    public:
        vector<Monomial> parse(string equation);
};
