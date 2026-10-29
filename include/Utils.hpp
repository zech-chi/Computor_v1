#pragma once

#include <iostream>
#include <string>
#include <exception>
#include <vector>
#include <map>
#include <sstream>
#include <cmath>
#include <climits>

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