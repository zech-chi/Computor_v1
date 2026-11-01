#include "../include/parsing.hpp"
#include "../include/Utils.hpp"

string Parsing::trim(const string& str) {
    const string whitespace = " \t\n\r\f\v";

    size_t start = str.find_first_not_of(whitespace);

    if (start == string::npos) {
        return "";
    }

    size_t end = str.find_last_not_of(whitespace);

    return str.substr(start, end - start + 1);
}

void Parsing::split_equation(string equation, string& left_side, string& right_side) {
    const string whitespace = " \t\n\r\f\v";
    size_t equal_pos = equation.find('=');
    if (equal_pos == string::npos) {
        throw invalid_argument("Equation must contain an '=' sign.");
    }
    left_side = equation.substr(0, equal_pos);
    right_side = equation.substr(equal_pos + 1);
}

void Parsing::validate_characters(string expression) {
    for (char c : expression) {
        if (!isdigit(c) && c != 'X' && c != 'x' && c != '^' && c != '*' && c != '+' && c != '-' && c != '.' && !isspace(c)) {
            throw invalid_argument(string("Invalid character in equation: ") + c);
        }
    }
}


double Parsing::parse_coefficient(const string& str) {
    istringstream input(str);
    double coefficient;

    if (!(input >> coefficient) || !my_isfinite(coefficient)) {
        throw invalid_argument("Invalid coefficient " + str);
    }

    input >> ws;

    if (!input.eof()) {
        throw invalid_argument("Unexpected character after coefficient " + str);
    }

    return coefficient;
}

int Parsing::parse_exponent(const string& str) {
    istringstream input(str);
    char x;
    char caret;
    int exponent = 0;

    if (!(input >> x) || (x != 'X' && x != 'x')) {
        throw invalid_argument("Expected X or x: " + str);
    }

    // skip whitespaces of course:
    input >> ws;

    // without exponent means that X ^ 1
    if (input.eof()) {
        return 1;
    }

    // now lets check for ^ and what after it
    if (!(input >> caret) || caret != '^') {
        throw invalid_argument("Expected ^ after x: " + str);
    }

    // lets skip the whitespaces
    input >> ws;

    if (!std::isdigit(input.peek())) {
        throw std::invalid_argument("Expected an integer exponent: " + str);
    }

    while (isdigit(input.peek())) {
        int digit = input.get() - '0'; // remember after calling get the input.peek gets the next char

        /*
            checking overflow: exponent * 10 + digit <= MAX
            means we need to check that: exponent <= (MAX - digit) / 10;
        */

        if (exponent > (INT_MAX - digit) / 10) {
            throw std::invalid_argument("Exponent is too large: " + str);
        }

        exponent = exponent * 10 + digit;
    }

    // skip whitespaces again
    input >> ws;

    // if anything else left after skiping the whitespace then; we got a parasite :)
    if (!input.eof()) {
        throw invalid_argument("Unexpected character after exponent: " + str);
    }

    return exponent;
}

void Parsing::parse_monomial(string monomial_str, vector<Monomial>& monomials, int sign) {
    /*
        what I can accept is:
        a * x^b
        x ^ b
        a

        avec a appartient a IR and can be stored in double
        and b appartient a IN and can be stored in int
    */
    string term = trim(monomial_str);

    if (term.empty()) {
        throw invalid_argument("Empty monomial!");
    }

    size_t start_pos = term.find('*');

    if (start_pos == string::npos) {
        if (term[0] == 'X' || term[0] == 'x') {
            // either X or X ^ b
            int exponent = parse_exponent(term);
            monomials.push_back(Monomial(sign, exponent));
        } else {
            // Standalone number and exponent = 0.
            double coefficient = parse_coefficient(term);
            monomials.push_back(Monomial(sign * coefficient, 0));  
        }
        
    } else {
        // handling this case a * x ^ b or a * x
        // lets first check if there is other *
        if (term.find('*', start_pos + 1) != string::npos) {
            throw invalid_argument("Multiple '*' symbol in monomial!");
        }

        // I will split a * X or a * X^b into its two parts.
        // left part is a --> to handle with parse_cofficient
        // right parst is X or X ^ b ---> to handle with parse_exponent
        string coefficient_str = trim(term.substr(0, start_pos));
        string exponent_str = trim(term.substr(start_pos + 1));

        // parse them
        double coefficient = parse_coefficient(coefficient_str);
        int exponent = parse_exponent(exponent_str);

        monomials.push_back(Monomial(sign * coefficient, exponent));
    }
}

void Parsing::parse_side(string side, vector<Monomial>& monomials, int sign) {
    // split the side into monomials based on '+' and '-' signs
    if (side.empty())
        throw invalid_argument("Empty side of equation.");

    size_t i = 0;
    while (i < side.size()) {

        int term_sign = 1;
        if (side[i] == '+') {
            ++i;
        } else if (side[i] == '-') {
            term_sign *= -1;
            ++i;
        }

        size_t start = i;
        size_t end = i;
        while (end < side.size() && side[end] != '+' && side[end] != '-') {
            ++end;
        }
        
        string term = trim(side.substr(start, end - start));
        if (term.empty()) {
            throw invalid_argument("Missing monomial after sign.");
        }
        
        parse_monomial(term, monomials, sign * term_sign); // examples: 9.3 * X^2 , 10, -X^2
        i = end;
    }
}

vector<Monomial> Parsing::parse(string equation) {
    vector<Monomial> monomials;
    string left_side;
    string right_side;

    
    split_equation(equation, left_side, right_side);
    validate_characters(left_side);
    validate_characters(right_side);
    parse_side(trim(left_side), monomials, 1);
    parse_side(trim(right_side), monomials, -1);

    return monomials;
}

