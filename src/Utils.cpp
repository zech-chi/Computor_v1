#include "../include/Colors.hpp"
#include "../include/Utils.hpp"
#include <optional>
#include "../include/Options.hpp"
#include "../include/parsing.hpp"

void display_args_error() {
    cerr << RED << BOLD << "Error: Invalid argument! " << RESET << endl;
    cerr << BOLD << CYAN << "Usage: ./computor [polynomial]" << RESET << endl;
}

void display_options(const Options& options) {
    cout << BOLD << CYAN << "Options" << RESET << '\n';
    const char* names[] = {"verbose", "fractions", "radicals", "interactive", "help"};
    const bool values[] = {options.verbose, options.fractions, options.radicals,
                           options.interactive, options.help};

    for (int i = 0; i < 5; ++i) {
        cout << CYAN << "  " << names[i] << ": " << RESET
             << (values[i] ? GREEN : RED) << (values[i] ? "true" : "false")
             << RESET << '\n';
    }
    cout << CYAN << "  equation: " << RESET << YELLOW
         << (options.equation ? *options.equation : "(not provided)")
         << RESET << '\n';
}

void display_monomials(const vector<Monomial>& monomials) {
    cout << BOLD << CYAN << "Monomials (" << monomials.size() << ")"
         << RESET << '\n';

    if (monomials.empty()) {
        cout << YELLOW << "  (empty)" << RESET << '\n';
        return;
    }

    for (size_t i = 0; i < monomials.size(); ++i) {
        const Monomial& monomial = monomials[i];

        // Use a local stream to preserve precision without changing cout's settings.
        ostringstream coefficient;
        coefficient.precision(12);
        coefficient << monomial.coefficient;

        cout << CYAN << "  [" << i << "] " << RESET
             << (monomial.coefficient < 0 ? RED : GREEN)
             << coefficient.str() << RESET
             << " * " << MAGENTA << "X^" << monomial.exponent << RESET
             << "  (coefficient: " << YELLOW << coefficient.str() << RESET
             << ", exponent: " << YELLOW << monomial.exponent << RESET
             << ")\n";
    }
}


double my_sqrt(double number) {

    const double maximum = std::numeric_limits<double>::max();

    // Reject infinity and NaN without using a math-library function.
    if (!(number >= 0.0 && number <= maximum)) {
        throw invalid_argument("Square root requires a finite, nonnegative number.");
    }

    if (number == 0)
        return 0.0;

    // Scale into [1, 4) so Newton's method handles tiny and large values.
    double scaled = number;
    double factor = 1.0;

    while (scaled >= 4.0) {
        scaled /= 4.0;
        factor *= 2.0;
    }

    while (scaled < 1.0) {
        scaled *= 4.0;
        factor /= 2.0;
    }

    double guess = scaled;

    for (int i = 0; i < 20; ++i) {
        double next = (guess + scaled / guess) / 2.0;

        // Stop when floating-point precision prevents further improvement.
        if (next == guess)
            break;

        guess = next;
    }

    return guess * factor;
}

long long my_gcd(long long a, long long b) {
    if (a < 0)
        a = -a;
    if (b < 0)
        b = -b;

    while (b != 0) {
        long long remainder = a % b;
        a = b;
        b = remainder;
    }

    return a;
}

double my_abs(double value) {
    return value < 0 ? -value : value;
}

bool my_isfinite(double value) {
    const double maximum = numeric_limits<double>::max();

    return value >= -maximum && value <= maximum;
}

string format_fraction(long long numerator, long long denominator) {
    if (denominator == 0)
        throw invalid_argument("Cannot divide by 0!");
    
    if (denominator < 0) {
        numerator *= -1;
        denominator *= -1;
    }

    long long divisor = my_gcd(numerator, denominator);
    numerator /= divisor;
    denominator /= divisor;

    if (denominator == 1)
        return to_string(numerator);
    return to_string(numerator) + "/" + to_string(denominator);
}


string convert_to_fraction(double a, double b) {
    auto convert = [](double value) {
        ostringstream out;
        out << fixed << setprecision(6) << value;
        string s = out.str();
        s.erase(s.find('.'), 1);
        return stoll(s);
    };   

    try {
        return format_fraction(convert(a), convert(b));
    } catch (const exception&) {
        return "";
    }
}