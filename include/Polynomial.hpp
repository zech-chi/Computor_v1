#ifndef POLYNOMIAL_HPP
#define POLYNOMIAL_HPP
#include "./Utils.hpp"


struct Nommonomial
{
    double coefficient;
    int power;
};


class Polynomial {
    private:
        string polynome;
    public:
        Polynomial(const std::string& expr);
        void parse();
        // void info();
        // void reduce();
        // void solve();
};

#endif
