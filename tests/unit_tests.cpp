// Unit tests for the mandatory part.
// Run from the project root:
// make && c++ -std=c++23 tests/unit_tests.cpp src/Polynomial.cpp src/Utils.cpp src/parsing.cpp -o objects/unit_tests && ./objects/unit_tests
#include "../include/Utils.hpp"
#include "../include/parsing.hpp"
#include "../include/Polynomial.hpp"
#include <cstdio>
#include <sys/wait.h>

int passed = 0;
int failed = 0;

void check(const string& name, const string& expected, const string& actual) {
    if (expected == actual) {
        ++passed;
        cout << "PASS  " << name << '\n';
        return;
    }
    ++failed;
    cout << "FAIL  " << name << '\n'
         << "--- expected\n" << expected << '\n'
         << "--- got\n" << actual << '\n'
         << "---\n";
}

void check(const string& name, bool condition) {
    check(name, "true", condition ? "true" : "false");
}

// Parsed terms written as "coefficient:exponent ...", or "error".
string parse(const string& equation) {
    try {
        Parsing parser;
        ostringstream out;
        for (const Monomial& term : parser.parse(equation))
            out << (out.str().empty() ? "" : " ") << term.coefficient << ':' << term.exponent;
        return out.str();
    } catch (const invalid_argument&) {
        return "error";
    }
}

// Everything the solver prints, or "error".
string solve(const string& equation) {
    ostringstream out;
    streambuf* old = cout.rdbuf(out.rdbuf());
    string result;
    try {
        Parsing parser;
        Polynomial polynomial(parser.parse(equation));
        polynomial.solve();
        result = out.str();
    } catch (const invalid_argument&) {
        result = "error";
    }
    cout.rdbuf(old);
    return result;
}

string first_line(const string& text) {
    return text.substr(0, text.find('\n'));
}

string after_first_line(const string& text) {
    size_t end = text.find('\n');
    return end == string::npos ? "" : text.substr(end + 1);
}

// Runs a shell command and returns its exit status, filling `output`.
int run(const string& command, string& output) {
    output.clear();
    FILE* pipe = popen((command + " 2>&1").c_str(), "r");
    if (!pipe)
        return -1;
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), pipe))
        output += buffer;
    int status = pclose(pipe);
    return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
}

void test_helpers() {
    cout << "\n== Helpers ==\n";
    check("sqrt(0)", my_sqrt(0) == 0);
    check("sqrt(1)", my_sqrt(1) == 1);
    check("sqrt(9)", my_sqrt(9) == 3);
    check("sqrt(0.25)", my_sqrt(0.25) == 0.5);
    check("sqrt(2)", my_abs(my_sqrt(2) - 1.4142135623730951) < 1e-15);
    check("sqrt(1e300)", my_abs(my_sqrt(1e300) / 1e150 - 1) < 1e-15);
    check("sqrt(1e-300)", my_abs(my_sqrt(1e-300) / 1e-150 - 1) < 1e-15);
    bool thrown = false;
    try { my_sqrt(-1); } catch (const invalid_argument&) { thrown = true; }
    check("sqrt(-1) is refused", thrown);
    check("fraction -0.2", "-1/5", to_fraction(-0.2, ""));
    check("fraction 0.4 with i", "2i/5", to_fraction(0.4, "i"));
    check("fraction 1/3", "1/3", to_fraction(1.0 / 3.0, ""));
    check("fraction of a whole number", "-3", to_fraction(-3, ""));
    check("fraction of 0", "0", to_fraction(0, ""));
    check("no fraction for sqrt(2)", "1.41421i", to_fraction(my_sqrt(2), "i"));
    check("no fraction for a tiny number", "1e-10", to_fraction(1e-10, ""));
    check("no fraction for a huge number", "1e+20", to_fraction(1e20, ""));
    check("abs(-2.5)", my_abs(-2.5) == 2.5);
    check("abs(2.5)", my_abs(2.5) == 2.5);
    check("1 is finite", my_isfinite(1));
    check("infinity is not finite", !my_isfinite(numeric_limits<double>::infinity()));
    check("NaN is not finite", !my_isfinite(numeric_limits<double>::quiet_NaN()));
}

void test_parser() {
    cout << "\n== Parser ==\n";
    check("right side changes sign", "5:0 4:1 -9.3:2 -1:0",
          parse("5 * X^0 + 4 * X^1 - 9.3 * X^2 = 1 * X^0"));
    check("negative first term", "-2:1 3:0", parse("-2 * X^1 = -3 * X^0"));
    check("negative term after +", "5:0 -3:1 -1:0", parse("5 * X^0 + -3 * X^1 = 1 * X^0"));
    check("= 0", "1:2", parse("1 * X^2 = 0"));
    check("no spaces", "5:0 4:1 -1:0", parse("5*X^0+4*X^1=1*X^0"));

    check("zero and decimal coefficients", "0:2 -0.5:1", parse("0 * X^2 - 0.5 * X^1 = 0"));

    // Not required by the subject, so not accepted.
    check("X^2 without a coefficient", "error", parse("X^2 = 0"));
    check("X without an exponent", "error", parse("5 * X = 0"));
    check("number without X^0", "error", parse("5 + 4 * X^1 = 0"));
    check("missing *", "error", parse("5X^2 = 0"));
    check("lowercase x", "error", parse("5 * x^2 = 0"));

    check("no '='", "error", parse("1 * X^0"));
    check("two '='", "error", parse("1 * X^0 = 1 * X^0 = 0"));
    check("empty input", "error", parse(""));
    check("empty left side", "error", parse("= 0"));
    check("empty right side", "error", parse("1 * X^1 ="));
    check("unknown letter", "error", parse("1 * Y^1 = 0"));
    check("bad number", "error", parse("1.2.3 * X^1 = 0"));
    check("negative exponent", "error", parse("1 * X^-1 = 0"));
    check("decimal exponent", "error", parse("1 * X^1.5 = 0"));
    check("exponent too large", "error", parse("1 * X^99999999999 = 0"));
    check("sign without a term", "error", parse("1 * X^1 + = 0"));
}

void test_solver() {
    cout << "\n== Solver ==\n";
    check("0 = 0", "Reduced form: 0 * X^0 = 0\nAny real number is a solution.\n",
          solve("0 * X^0 = 0"));
    check("everything cancels", "Reduced form: 0 * X^0 = 0\nAny real number is a solution.\n",
          solve("1 * X^2 + 3 * X^1 = 3 * X^1 + 1 * X^2"));
    check("0.1 + 0.2 = 0.3", "Reduced form: 0 * X^0 = 0\nAny real number is a solution.\n",
          solve("0.1 * X^0 + 0.2 * X^0 = 0.3 * X^0"));
    check("nonzero constant", "Reduced form: 7 * X^0 = 0\nNo solution.\n",
          solve("7 * X^0 = 0"));

    check("reduced form: = 0 adds no term", "Reduced form: 1 * X^2 = 0",
          first_line(solve("1 * X^2 = 0")));
    check("reduced form: cancelled highest power is dropped", "Reduced form: 5 * X^0 + 4 * X^1 = 0",
          first_line(solve("5 * X^0 + 4 * X^1 + 1 * X^2 = 1 * X^2")));
    check("reduced form: order does not depend on the input", "Reduced form: -3 * X^0 + 2 * X^1 + 1 * X^2 = 0",
          first_line(solve("1 * X^2 + 2 * X^1 = 3 * X^0")));

    check("degree 1", "Polynomial degree: 1\nThe solution is:\n2\n",
          after_first_line(solve("3 * X^1 = 6 * X^0")));
    check("degree 1, solution 0 (not -0)", "Polynomial degree: 1\nThe solution is:\n0\n",
          after_first_line(solve("-4 * X^1 = 0")));
    check("X^2 cancels, leaving degree 1", "Polynomial degree: 1\nThe solution is:\n-1.25\n",
          after_first_line(solve("5 * X^0 + 4 * X^1 + 1 * X^2 = 1 * X^2")));
    check("0 * X^3 does not count in the degree", "Polynomial degree: 1\nThe solution is:\n0\n",
          after_first_line(solve("0 * X^3 + 1 * X^1 = 0")));

    const string positive = "Polynomial degree: 2\n"
                            "Discriminant is strictly positive, the two solutions are:\n";
    const string zero = "Polynomial degree: 2\nDiscriminant is zero, the solution is:\n";
    const string negative = "Polynomial degree: 2\n"
                            "Discriminant is strictly negative, the two complex solutions are:\n";

    check("two real solutions", positive + "-2\n2\n",
          after_first_line(solve("1 * X^2 - 4 * X^0 = 0")));
    check("two real solutions, no constant", positive + "0\n3\n",
          after_first_line(solve("1 * X^2 - 3 * X^1 = 0")));
    check("discriminant of 1", positive + "0\n1\n",
          after_first_line(solve("1 * X^2 - 1 * X^1 = 0")));
    check("very different solutions", positive + "1e-08\n1e+08\n",
          after_first_line(solve("1 * X^2 - 100000000 * X^1 + 1 * X^0 = 0")));
    check("very different solutions, b > 0", positive + "-1e+08\n-1e-08\n",
          after_first_line(solve("1 * X^2 + 100000000 * X^1 + 1 * X^0 = 0")));
    check("close but different solutions", positive + "1\n1.001\n",
          after_first_line(solve("1 * X^2 - 2.001 * X^1 + 1.001 * X^0 = 0")));
    check("one solution", zero + "-1\n",
          after_first_line(solve("1 * X^2 + 2 * X^1 + 1 * X^0 = 0")));
    check("one solution, X^2 = 0", zero + "0\n",
          after_first_line(solve("-1 * X^2 = 0")));
    check("one solution, decimals", zero + "-3\n",
          after_first_line(solve("0.1 * X^2 + 0.6 * X^1 + 0.9 * X^0 = 0")));
    check("two complex solutions", negative + "-1 + 2i\n-1 - 2i\n",
          after_first_line(solve("1 * X^2 + 2 * X^1 + 5 * X^0 = 0")));
    check("complex, no real part", negative + "0 + 1i\n0 - 1i\n",
          after_first_line(solve("1 * X^2 + 1 * X^0 = 0")));
    check("complex, negative X^2", negative + "1 + 2i\n1 - 2i\n",
          after_first_line(solve("-1 * X^2 + 2 * X^1 - 5 * X^0 = 0")));
    check("complex, not a fraction", negative + "-1/2 + 0.866025i\n-1/2 - 0.866025i\n",
          after_first_line(solve("1 * X^2 + 1 * X^1 + 1 * X^0 = 0")));
    check("one solution, decimals on both sides", zero + "1\n",
          after_first_line(solve("-1.5 * X^0 + 2.2 * X^1 + 2.5 * X^2 = -1.6 * X^0 + 2.4 * X^1 + 2.4 * X^2")));
    check("overflow is reported", "error",
          solve("1e200 * X^2 + 1e200 * X^0 = 0"));
}

// The reduced form and the rest are checked separately,
// so a failure shows which part differs from the subject.
void subject_example(const string& equation, const string& reduced, const string& rest) {
    const string output = solve(equation);
    check("reduced form of " + equation, "Reduced form: " + reduced, first_line(output));
    check("solution of     " + equation, rest, after_first_line(output));
}

void test_subject_examples() {
    cout << "\n== Subject examples ==\n";
    subject_example("5 * X^0 + 4 * X^1 - 9.3 * X^2 = 1 * X^0",
        "4 * X^0 + 4 * X^1 - 9.3 * X^2 = 0",
        "Polynomial degree: 2\n"
        "Discriminant is strictly positive, the two solutions are:\n0.905239\n-0.475131\n");
    subject_example("5 * X^0 + 4 * X^1 = 4 * X^0",
        "1 * X^0 + 4 * X^1 = 0",
        "Polynomial degree: 1\nThe solution is:\n-0.25\n");
    subject_example("8 * X^0 - 6 * X^1 + 0 * X^2 - 5.6 * X^3 = 3 * X^0",
        "5 * X^0 - 6 * X^1 + 0 * X^2 - 5.6 * X^3 = 0",
        "Polynomial degree: 3\n"
        "The polynomial degree is strictly greater than 2, I can't solve.\n");
    subject_example("6 * X^0 = 6 * X^0", "0 * X^0 = 0", "Any real number is a solution.\n");
    subject_example("10 * X^0 = 15 * X^0", "-5 * X^0 = 0", "No solution.\n");
    subject_example("1 * X^0 + 2 * X^1 + 5 * X^2 = 0",
        "1 * X^0 + 2 * X^1 + 5 * X^2 = 0",
        "Polynomial degree: 2\n"
        "Discriminant is strictly negative, the two complex solutions are:\n"
        "-1/5 + 2i/5\n-1/5 - 2i/5\n");
}

void test_program() {
    cout << "\n== Program ==\n";
    const string equation = "'3 * X^1 = 6 * X^0'";
    string from_argument, from_stdin, output;

    check("argument: exit code 0", run("./computor " + equation, from_argument) == 0);
    check("argument: finds the solution",
          from_argument.find("The solution is:\n2\n") != string::npos);
    check("stdin: exit code 0", run("echo " + equation + " | ./computor", from_stdin) == 0);
    check("stdin: same output as argument", from_argument, from_stdin);
    check("bad equation: exit code 1", run("./computor 'hello'", output) == 1);
    check("empty stdin: exit code 1", run("./computor < /dev/null", output) == 1);
    check("two arguments: exit code 1", run("./computor a b", output) == 1);
}

int main() {
    test_helpers();
    test_parser();
    test_solver();
    test_subject_examples();
    test_program();

    cout << "\n" << passed << " passed, " << failed << " failed, "
         << passed + failed << " total\n";
    return failed == 0 ? 0 : 1;
}
