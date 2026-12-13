#pragma once

#include "ExprTree.hpp"
#include <string>
#include <vector>

class ExpressionParser {
public:
    ExpressionParser(std::string expr);

    double eval(double x) const;
    double derivative(double x) const;
    double taylorEval(double x0, int degree, double x) const;
    NodePtr buildSymbolicDerivative(std::vector<DiffStepRecord>& steps) const;
    std::string toPgfPlot() const;
    bool isValid() const;

private:
    std::string expr_;
    bool valid_;
};