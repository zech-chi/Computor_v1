#include "../include/Polynomial.hpp"

Polynomial::Polynomial(const vector<Monomial>& monomials)
    : monomials(monomials)
{
    // sizes helps us detect rounding errors: a result tiny next to its size is really 0.
    // Example: 0.1 * X^0 + 0.2 * X^0 = 0.3 * X^0 leaves 5.55112e-17 instead of 0.
    // Without sizes, we would print "No solution." instead of "Any real number is a solution."
    map<int, double> sizes;

    for (const Monomial& term : monomials) {
        poly[term.exponent] += term.coefficient;
        sizes[term.exponent] += my_abs(term.coefficient);
    }


    for (auto& [exponent, coefficient] : poly) {
        if (!my_isfinite(coefficient) || !my_isfinite(sizes[exponent])) {
            throw invalid_argument("Numerical overflow during reduction.");
        }

        // A leftover smaller than tolerance is a rounding error, so it becomes 0.
        // epsilon = 2.22045e-16 (precision of a double).
        // We multiply by sizes because bigger numbers have bigger rounding errors.
        double tolerance = numeric_limits<double>::epsilon() * sizes[exponent];
        if (my_abs(coefficient) <= tolerance) {
            coefficient = 0;
        }
    }
}


void Polynomial::display_reduced_form() const {
    cout << "Reduced form: ";

    if (poly.empty()) {
        cout << "0 * X^0 = 0" << endl;
        return;
    }


    bool mono_displayed = false;

    for (auto it = poly.begin(); it != poly.end(); ++it) {
        int exponent = it->first;
        double coefficient = it-> second;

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
    
    cout << "The solution is:" << endl;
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

    // 0.1 or 0.6 are not exact in a double, so delta can be a tiny number instead of 0.
    // Compared to b^2, a delta this small is only a rounding error.
    if (my_abs(delta) <= 1e-12 * b * b) {
        delta = 0;
    }

    if (delta > 0) {
        double root = my_sqrt(delta);
        double x1;
        double x2;

        // Subtracting two close numbers loses digits, so we only use the formula
        // where b and root add up. The other solution comes from x1 * x2 = c / a.
        if (b > 0) {
            x1 = 0.5 * (-b - root) / a;
            x2 = c / (a * x1);
        } else {
            x2 = 0.5 * (-b + root) / a;
            x1 = c / (a * x2);
        }

        if (!my_isfinite(x1) || !my_isfinite(x2)) {
            throw invalid_argument("Solutions exceed the supported numerical range.");
        }

        if (x1 == 0) {
            x1 = 0.0;
        }
        
        if (x2 == 0) {
            x2 = 0.0;
        }

        cout << "Discriminant is strictly positive, the two solutions are:" << '\n';
        cout << x1 << '\n' << x2 << '\n';


    } else if (delta < 0) {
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

        cout << "Discriminant is strictly negative, the two complex solutions are:" << endl;

        cout << to_fraction(real, "") << " + " << to_fraction(imaginary, "i") << '\n';
        cout << to_fraction(real, "") << " - " << to_fraction(imaginary, "i") << '\n';


    } else {
        double solution = -b / (2.0 * a);

        if (!my_isfinite(solution)) {
            throw invalid_argument("Solution exceeds the supported numerical range.");
        }

        if (solution == 0) {
            solution = 0.0;
        }
          
        cout << "Discriminant is zero, the solution is:" << '\n';
        cout << solution << '\n';
    }
}


void Polynomial::solve() {
    // remove the highest powers while their coefficient is 0,
    // so the last one left gives the degree
    while (!poly.empty() && poly.rbegin()->second == 0) {
        poly.erase(poly.rbegin()->first);
    }

    display_reduced_form();


    int degree = get_degree();

    // you need to come back to this case displaying 0 = 0 ain't help seeing it clear
    if (degree == -1) {
        cout << "Any real number is a solution." << endl;
        return;
    }

    if (degree == 0) {
        cout << "No solution." << endl;
        return;
    }

    // display polynom degree
    cout << "Polynomial degree: ";
    cout << degree << endl;

    if (degree > 2) {
        cout << "The polynomial degree is strictly greater than 2, I can't solve." << endl;
        return;
    }

    if (degree == 1) {
        solve_degree_one();
        return;
    }

    solve_degree_two();
}
