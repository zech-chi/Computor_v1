#include "../include/Polynomial.hpp"

Polynomial::Polynomial(const vector<Monomial>& monomials,
                       const Options& options)
    : monomials(monomials), options(options)
{
    map<int, double> sizes;

    for (const Monomial& term : monomials) {
        poly[term.exponent] += term.coefficient;
        sizes[term.exponent] += my_abs(term.coefficient);
    }


    for (auto& [exponent, coefficient] : poly) {
        if (!my_isfinite(coefficient) || !my_isfinite(sizes[exponent])) {
            throw invalid_argument("Numerical overflow during reduction.");
        }
        double tolerance = numeric_limits<double>::epsilon() * sizes[exponent];
        if (my_abs(coefficient) <= tolerance) {
            coefficient = 0;
        }
    }
}


void Polynomial::display_reduced_form() const {
    // if verbose enabled display clarification
    if (options.verbose) {
        cout << YELLOW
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

void Polynomial::solve_degree_one() {
    double a = poly.at(1);

    // the constant term may be absent.
    auto it = poly.find(0);
    double b = (it != poly.end()) ? it->second : 0.0;

    b *= -1;

    if (b == 0) {
        b = 0.0;
    }

    double solution = b / a;

    if (!my_isfinite(solution)) {
        throw invalid_argument("Solution exceeds the supported numerical range.");
    }

    if (solution == 0) {
        solution = 0.0;
    }
    
    string fraction;
    if (options.fractions)
        fraction = convert_to_fraction(b, a);

    if (options.verbose) {
        cout << YELLOW
            << a << " * X = " << b << endl;

        if (!fraction.empty()) {
            cout << "X = " << fraction;
        } else {
            cout << "X = " << b << "/" << a << endl
                << "X = " << solution;
        }

        cout << RESET << endl;
    }


    cout << BOLD << CYAN << "The solution is:" << RESET << endl;

    if (!fraction.empty())
        cout << fraction << endl;
    else
        cout << solution << endl;
}

void Polynomial::solve_degree_two() {
    // identify a, b, c
    double a = poly.at(2);
    
    auto it_b = poly.find(1);
    auto it_c = poly.find(0);

    double b = (it_b != poly.end()) ? it_b->second : 0.0;
    double c = (it_c != poly.end()) ? it_c->second : 0.0;

    double delta = b * b - 4.0 * a * c;

    const double maximum = numeric_limits<double>::max();

    if (!(delta >= -maximum && delta <= maximum)) {
        throw std::invalid_argument("Numerical overflow while calculating the discriminant.");
    }

    if (options.verbose) {
        cout << YELLOW
             << "a = " << a << ", b = " << b << ", c = " << c << endl
             << "Delta = b^2 - 4 * a * c\n"
             << "Delta = (" << b << ") * (" << b << ")"
             << " - 4 * (" << a << ") * (" << c << ")\n"
             << "Delta = " << delta
             << RESET << endl;
    }

    if (delta > 0) {
        if (options.verbose) {
            cout << YELLOW << "This equation admits two distinct real (IR) solutions!" << RESET << endl;
        }

        double root = my_sqrt(delta);
        double x1 = 0.5 * (-b - root) / a;
        double x2 = 0.5 * (-b + root) / a;

        if (!my_isfinite(x1) || !my_isfinite(x2)) {
            throw invalid_argument("Solutions exceed the supported numerical range.");
        }

        if (x1 == 0) {
            x1 = 0.0;
        }
        
        if (x2 == 0) {
            x2 = 0.0;
        }

        if (options.verbose) {
            cout << YELLOW
                 << "sqrt(delta) = " << root << '\n';

            cout << "X1 = (-b - sqrt(delta)) / (2 * a)\n";
            cout << "X1 = (-(" << b << ") - " << root
                 << ") / (2 * (" << a << "))\n";
            cout << "X1 = " << x1 << "\n\n";

            cout << "X2 = (-b + sqrt(delta)) / (2 * a)\n";
            cout << "X2 = (-(" << b << ") + " << root
                 << ") / (2 * (" << a << "))\n";
            cout << "X2 = " << x2 << '\n'
                 << RESET;
        }

        cout << BOLD << CYAN
             << "Discriminant is strictly positive, the two solutions are:"
             << RESET << '\n';
        cout << x1 << '\n' << x2 << '\n';


    } else if (delta < 0) {
        if (options.verbose) {
            cout << YELLOW << "This equation admits two distinct complex (IC) solutions!" << RESET << endl;
        }
        
        double root = my_sqrt(-delta);
        double real = -b / (2.0 * a);

        if (real == 0) {
            real = 0.0;
        }

        // to display + or - before term contains i I need to make sure that a become positive
        double aa = (a < 0) ? -a : a;
        double imaginary = root / (2.0 * aa);

        if (!my_isfinite(real) || !my_isfinite(imaginary)) {
            throw invalid_argument("Solutions exceed the supported numerical range.");
        }

        if (options.verbose) {
            cout << YELLOW
                 << "sqrt(-delta) = " << root << endl;

            cout << "Real part = -b / (2 * a)\n";
            cout << "Real part = -(" << b << ") / (2 * (" << a << "))\n";
            cout << "Real part = " << real << "\n\n";

            cout << "Imaginary magnitude = sqrt(-delta) / (2 * |a|)\n";
            cout << "Imaginary magnitude = " << root
                 << " / (2 * " << aa << ")\n";
            cout << "Imaginary magnitude = " << imaginary << "\n\n";

            cout << "X1 = " << real << " + " << imaginary << "i\n";
            cout << "X2 = " << real << " - " << imaginary << "i\n"
                 << RESET;
        }

        cout << BOLD << CYAN
             << "Discriminant is strictly negative, the two complex solutions are:"
             << RESET << endl;

        cout << real << " + " << imaginary << "i\n";
        cout << real << " - " << imaginary << "i\n";


    } else {
        if (options.verbose) {
            cout << YELLOW << "This equation admits one real (IR) solution!" << RESET << endl;
        }

        double solution = -b / (2.0 * a);

        if (!my_isfinite(solution)) {
            throw invalid_argument("Solution exceeds the supported numerical range.");
        }

        if (solution == 0) {
            solution = 0.0;
        }
          
        if (options.verbose) {
            cout << YELLOW << "X = -b / (2 * a)" << endl;
            cout << "X = -(" << b << ") / " << "(" << 2 << " * " << a << ")" << endl;
            cout << "X = " << solution << endl;
            cout << RESET;
        }

        cout << BOLD << CYAN
             << "Discriminant is zero, the solution is:"
             << RESET << '\n';
        cout << solution << '\n';
    }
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

    if (degree == 1) {
        solve_degree_one();
        return;
    }

    solve_degree_two();
}
