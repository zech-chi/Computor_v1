#pragma once

#include <iostream>
#include <string>
#include <exception>
#include <vector>
#include <map>
#include <sstream>
#include <limits>
#include <climits>

using namespace std;

#define DEBUG true


struct Monomial
{
    double coefficient;
    int exponent;
};

void display_args_error();
void display_monomials(const vector<Monomial>& monomials);
double my_sqrt(double number);
double my_abs(double value);
bool my_isfinite(double value);
string to_fraction(double value, const string& symbol);
