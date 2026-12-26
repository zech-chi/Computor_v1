#include "../include/Utils.hpp"
#include "../include/parsing.hpp"

// void display_args_error() {
//     cerr << "Error: Invalid argument! " << endl;
//     cerr << "Usage: ./computor [polynomial]" << endl;
// }

// void display_monomials(const vector<Monomial>& monomials) {
//     cout << "Monomials (" << monomials.size() << ")" << '\n';

//     if (monomials.empty()) {
//         cout << "  (empty)" << '\n';
//         return;
//     }

//     for (size_t i = 0; i < monomials.size(); ++i) {
//         const Monomial& monomial = monomials[i];

//         // Use a local stream to preserve precision without changing cout's settings.
//         ostringstream coefficient;
//         coefficient.precision(12);
//         coefficient << monomial.coefficient;

//         cout << "  [" << i << "] "
//              << coefficient.str()
//              << " * " << "X^" << monomial.exponent
//              << "  (coefficient: " << coefficient.str()
//              << ", exponent: " << monomial.exponent
//              << ")\n";
//     }
// }


double my_sqrt(double number) {

    const double maximum = std::numeric_limits<double>::max();

    if (!(number >= 0.0 && number <= maximum)) {
        throw invalid_argument("Square root requires a finite, nonnegative number.");
    }

    if (number == 0)
        return 0.0;
    
    double low = 0.0;
    double high = number + 1.0;

    while (true) {
        double middle = (low + high) / 2.0;

        if (middle == low || middle == high)
            break;

        if (middle * middle > number)
            high = middle;
        else
            low = middle;
    }

    return low;
}

double my_abs(double value) {
    return value < 0 ? -value : value;
}

bool my_isfinite(double value) {
    const double maximum = numeric_limits<double>::max();

    return value >= -maximum && value <= maximum;
}

// Writes a value as a fraction: -0.2 gives "-1/5", and 0.4 with the symbol "i" gives "2i/5".
// We try the denominators 1, 2, 3... and keep the first one that gives a whole numerator.
// If there is none (a square root that is not exact, for example), we keep the decimal.
string to_fraction(double value, const string& symbol) {
    ostringstream out;

    for (int denominator = 1; denominator <= 1000; ++denominator) {
        double numerator = value * denominator;

        if (my_abs(numerator) >= 1000000)
            break;

        int whole = numerator < 0 ? numerator - 0.5 : numerator + 0.5;

        if (my_abs(numerator - whole) <= 1e-12 * my_abs(numerator)) {
            out << whole << symbol;
            if (denominator != 1)
                out << '/' << denominator;
            return out.str();
        }
    }

    out << value << symbol;
    return out.str();
}
