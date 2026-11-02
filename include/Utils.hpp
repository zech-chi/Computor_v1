#pragma once

#include <iostream>
#include <string>
#include <exception>
#include <vector>
#include <map>
#include <sstream>
#include <limits>
#include <climits>
#include <optional>

using namespace std;

#include "Colors.hpp"

#define DEBUG true


struct Monomial
{
    double coefficient;
    int exponent;
};

void display_args_error();
struct Options;
void display_options(const Options& options);
void display_monomials(const vector<Monomial>& monomials);
double my_sqrt(double number);
long long my_gcd(long long a, long long b);
double my_abs(double value);
bool my_isfinite(double value);
// string format_fraction(long long numerator,
//                        long long denominator,
//                        bool imaginary = false);