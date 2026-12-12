#pragma once

#include "ExprTree.hpp"
#include <string>
#include <vector>

// Вычисления по строке без дерева, а дерево строим только для пошаговой символьной производной
class ExpressionParser {
public:
    explicit ExpressionParser(std::string expr);

    std::string toPgfPlot() const;
    double eval(double x) const;
    double derivative(double x) const;
    double taylorEval(double x0, int degree, double x) const;
    NodePtr buildSymbolicDerivative(std::vector<DiffStepRecord>& steps) const;
    bool isValid() const;

private:
    std::string expr_;
    bool valid_;
};