#pragma once

#include "Parser.hpp"
#include <string>
#include <vector>

// вывод в LaTeX со всеми шагами вычисления производной и графиком, без картинок
class LatexReport {
public:
    LatexReport(std::string texPath);

    virtual ~LatexReport() = default;
    virtual void open();
    virtual void writeFunction(std::string exprText);
    virtual void writeDerivativeProcess(std::vector<DiffStepRecord> steps, const Node* finalDeriv);
    virtual void writePlot(ExpressionParser parser, double x0);
    virtual void writeTaylor(double x0, int degree, double valAtX0, double derivAtX0);
    virtual void close();


private:
    std::string texPath_;
};