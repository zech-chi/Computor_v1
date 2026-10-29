// Build from the project root:
// c++ -Wall -Wextra -Werror -std=c++23 tests/main_for_testing.cpp src/parsing.cpp -o /tmp/main_for_testing
// Run: /tmp/main_for_testing [path/to/test.txt]
#include "../include/parsing.hpp"
#include <fstream>
#include <iomanip>
#include <algorithm>

namespace {

// Make whitespace visible without modifying the equation passed to the parser.
string visible(const string& text) {
    string result = "\"";
    for (unsigned char c : text) {
        switch (c) {
            case '\t': result += "\\t"; break;
            case '\r': result += "\\r"; break;
            case '\n': result += "\\n"; break;
            case '\\': result += "\\\\"; break;
            case '"': result += "\\\""; break;
            default: result += static_cast<char>(c); break;
        }
    }
    return result + '"';
}

} // namespace

int main(int argc, char** argv) {
    if (argc > 2) {
        cerr << "Usage: " << argv[0] << " [path/to/test.txt]\n";
        return 2;
    }

    const string path = argc == 2 ? argv[1] : "tests/test.txt";
    ifstream file(path);
    if (!file) {
        cerr << RED << "Cannot open test file: " << path << RESET << '\n';
        return 2;
    }

    cout << BOLD << CYAN << "=== Parser value tests ===" << RESET
         << "\nFile: " << path << "\n\n";

    size_t line_number = 0;
    size_t total = 0;
    size_t passed = 0;
    size_t format_errors = 0;
    string line;

    while (getline(file, line)) {
        ++line_number;
        // Remove a Windows line ending, preserving all equation whitespace.
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty() || line[0] == '#')
            continue;

        const size_t tab = line.find('\t');
        const string expected = line.substr(0, tab);
        if (tab == string::npos || (expected != "ACCEPT" && expected != "REJECT")) {
            ++format_errors;
            cout << RED << "FORMAT ERROR at line " << line_number << RESET
                 << ": expected ACCEPT or REJECT followed by a tab\n"
                 << "  " << visible(line) << "\n\n";
            continue;
        }

        const size_t values_tab = line.rfind('\t');
        vector<Monomial> expected_terms;
        bool valid_values = values_tab > tab;
        if (expected == "ACCEPT" && valid_values) {
            istringstream values(line.substr(values_tab + 1));
            string token;
            while (values >> token) {
                istringstream pair(token);
                double coefficient;
                int exponent;
                char colon;
                if (!(pair >> coefficient >> colon >> exponent) || colon != ':' ||
                    !isfinite(coefficient) || exponent < 0 || pair.peek() != EOF) {
                    valid_values = false;
                    break;
                }
                expected_terms.push_back(Monomial(coefficient, exponent));
            }
        }
        if (expected == "ACCEPT" && (!valid_values || expected_terms.empty())) {
            ++format_errors;
            cout << RED << "FORMAT ERROR at line " << line_number << RESET
                 << ": expected ACCEPT, equation, and coefficient:exponent pairs\n";
            continue;
        }
        const string equation = expected == "ACCEPT"
            ? line.substr(tab + 1, values_tab - tab - 1)
            : line.substr(tab + 1);
        string actual = "ACCEPT";
        string error;
        vector<Monomial> monomials;
        try {
            Parsing parser;
            monomials = parser.parse(equation);
        } catch (const invalid_argument& e) {
            actual = "REJECT";
            error = e.what();
        } catch (const exception& e) {
            actual = "ERROR";
            error = e.what();
        } catch (...) {
            actual = "ERROR";
            error = "Unknown exception";
        }

        ++total;
        bool success = actual == expected && monomials.size() == expected_terms.size();
        for (size_t i = 0; i < monomials.size() && i < expected_terms.size(); ++i) {
            const double got = monomials[i].coefficient;
            const double want = expected_terms[i].coefficient;
            // Allow floating-point rounding; exponent and vector order must match exactly.
            const bool coefficient_matches = isfinite(got) &&
                fabs(got - want) <= 1e-12 * max(1.0, fabs(want));
            if (!coefficient_matches || monomials[i].exponent != expected_terms[i].exponent)
                success = false;
        }
        if (success)
            ++passed;

        cout << (success ? GREEN : RED) << BOLD
             << (success ? "PASS" : "FAIL") << RESET
             << " #" << total << " (line " << line_number << ")"
             << " | expected " << expected << " | actual " << actual << '\n'
             << "  Input: " << visible(equation) << '\n';

        cout << CYAN << "  Expected: " << RESET;
        if (expected == "REJECT") cout << "syntax rejection (no vector)";
        for (size_t i = 0; i < expected_terms.size(); ++i) {
            if (i != 0) cout << ", ";
            cout << '[' << i << "] " << setprecision(12)
                 << expected_terms[i].coefficient << " * X^" << expected_terms[i].exponent;
        }
        cout << '\n';
        if (expected == "ACCEPT" && actual == "ACCEPT" && monomials.size() != expected_terms.size())
            cout << RED << "  Term count mismatch: expected " << expected_terms.size()
                 << ", got " << monomials.size() << RESET << '\n';

        if (!error.empty()) {
            cout << YELLOW << "  Reason: " << RESET << error << '\n';
        } else {
            cout << CYAN << "  Parsed: " << RESET;
            for (size_t i = 0; i < monomials.size(); ++i) {
                if (i != 0)
                    cout << ", ";
                cout << '[' << i << "] " << setprecision(12)
                     << monomials[i].coefficient << " * X^" << monomials[i].exponent;
            }
            cout << '\n';
        }
        cout << '\n';
    }

    if (file.bad()) {
        cerr << RED << "Error while reading " << path << RESET << '\n';
        return 2;
    }

    const bool success = total > 0 && passed == total && format_errors == 0;
    cout << BOLD << (success ? GREEN : RED) << "=== Summary ===" << RESET
         << "\nPassed: " << passed << '/' << total
         << " | Failed: " << total - passed
         << " | Format errors: " << format_errors << '\n'
         << "Checks term count, order, coefficients (tolerance 1e-12 * max(1, |expected|)), and exact exponents.\n";
    if (total == 0)
        cerr << RED << "No test cases found.\n" << RESET;

    // 0: all pass; 1: mismatches; 2: file or test-format problems.
    if (format_errors != 0 || total == 0)
        return 2;
    return success ? 0 : 1;
}
