#pragma once
#include "./Utils.hpp"
#include "./Options.hpp"
///////////////////////// to remove ///////////////////////////////////
/*
    1. Parse the equation.
       - The parser already moves right-side terms to the left.
       - Do not reverse their signs again.

    2. Reduce the polynomial.
       - Combine coefficients with the same exponent.
       - Remove terms whose resulting coefficient is zero.
       - Sort terms by exponent for consistent display.
       - If no terms remain, display: 0 = 0.

    3. Display the reduced form.

    4. Determine the degree AFTER reduction.
       - Highest exponent with a nonzero coefficient.
       - Handle the zero polynomial separately:
         mathematically, its degree is undefined.

    5. Solve.
       - Zero polynomial: all real numbers are solutions.
       - Nonzero constant: no solution.
       - Degree > 2: report that the solver cannot solve it.
         This does NOT mean that there are no solutions.

       - Degree 1: bX + c = 0
         x = -c / b.

       - Degree 2: aX² + bX + c = 0
         Missing terms have coefficient zero.
         delta = b² - 4ac.

         delta > 0:
             Two distinct real solutions.
             x = (-b ± sqrt(delta)) / (2a).

         delta == 0:
             One distinct real solution, with multiplicity 2.
             x = -b / (2a).

         delta < 0:
             No real solutions; two complex conjugate solutions.
             x = -b / (2a) ± i * sqrt(-delta) / (2 * abs(a)).

    6. Format the results according to the selected flags.
*/
///////////////////////////// to remove /////////////////////////////////////////


/*
    display step by step how things become
    I need to implement a methode to check if the current step is : the Reduced form
    method to get the degree of the polynom
    and solving:
        ---> if degree of the polynome more than 2 stop here
        ---> if degree of the polynome is 2 then you have 3 cases:
            ++ delta > 0 : 2 solutions in IR
            ++ delta < 0 : 2 solutions in IC
            ++ delta = 0 : 1 solution in IR
        ---> if degree of the polynome is 1 then easy busy lemon squeezy
        ---> if something else there is 2 case
            ++ all IR numbers are a solution like this one : 7 = 7
            ++ ensemble vide (no solution) like this one   : 7 = 0
*/

class Polynomial {
private:
    // key: exponent and value: coefficient.
    map<int, double> poly; // sopranos
    vector<Monomial> monomials;
    Options options;
    


    void display_reduced_form() const;
    int get_degree() const;
    void solve_degree_one();
    void solve_degree_two();

public:
    Polynomial(const vector<Monomial>& monomials, const Options& options);
    void solve();
};

