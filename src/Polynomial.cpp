#include "../include/Polynomial.hpp"

Polynomial::Polynomial(const std::string& expr)  : polynome(expr)
{
    if (DEBUG) {
        cout << BOLD << YELLOW  << "Polynomial constructor called" << RESET << endl; 
    }
}


pair<string, string> get_left_and_right_expression(const string &s) {
    size_t pos = s.find('=');
    // if = not find so unvalid argument
    if (pos == string::npos) {
        throw invalid_argument("Invalid Polynome, should contain '='!\n");
    }
    string left_expression = s.substr(0, pos);
    string right_expression = s.substr(pos + 1);

    if (DEBUG) {
        cout << BOLD << YELLOW << "left_expression: \"" << left_expression << "\"" << endl;
        cout << BOLD << YELLOW << "right_expression: \"" << right_expression << "\"" << endl;
    }

    return {left_expression, right_expression};

}

// static bool isValid(char token) {
//     if (isdigit(token)) return true;
//     if (isspace(token)) return true;  
//     if (string("+-*^X=.").find(token) != string::npos) return true;
//     return false;
// }

static vector<pair<string, int>> getTokens(string &s) {
    vector<pair<string, int>> tokens;
    size_t start = 0;
    size_t pos = s.find_first_of("+-", start);

    while (pos != string::npos) {
        int sign = (s[pos] == '-') ? -1 : 1;
        tokens.push_back({ s.substr(start, pos - start), sign });
        start = pos + 1;
        pos = s.find_first_of("+-", start);
    }

    return tokens;
}

void displayTokens(const vector<pair<string, int>> &tokens) {
    for (auto [t, s]: tokens) {
        cout << t << " ";
        if (s == 1) cout << "Positive";
        else cout << "Negative";
        cout << endl;
    }
}

void Polynomial::parse() {
    if (DEBUG) {
        cout << BOLD << YELLOW  << "Parsing polynomial: " << polynome << RESET << endl;
    }

    /*
        step1: left_expression = right_expression
    */
    auto [left_expression, right_expression] = get_left_and_right_expression(polynome);
    /*
        step2: extract all tokens (Monomials not parsed yeat) from left_expression and right_expression
        pair<string, int>
        string to hold expression
        int to hold the sign
    */
    vector<pair<string, int>> left_tokens = getTokens(left_expression);
    vector<pair<string, int>> right_tokens = getTokens(right_expression);

    displayTokens(left_tokens);
    displayTokens(right_tokens);
}
