#include "Dump.hpp"
#include "ExprTree.hpp"
#include "Parser.hpp"

#include <iostream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    std::cout << "Enter Function:" << std::endl;
    std::string line;
    if (!std::getline(std::cin, line)) {
        return 1;
    }

    ExpressionParser parser(line);
    if (!parser.isValid()) {
        std::cout << "Error: Failed to parse expression!" << std::endl;
        return 1;
    }

    std::vector<DiffStepRecord> steps;
    NodePtr symDeriv = parser.buildSymbolicDerivative(steps);
    if (symDeriv == nullptr) {
        std::cout << "Error: Failed to differentiate expression!" << std::endl;
        return 1;
    }

    std::cout << std::endl << "--- Process of differentiation ---" << std::endl;
    for (size_t i = 0; i < steps.size(); ++i) {
        std::cout << (i + 1) << ". [" << steps[i].rule << "] ("
                  << steps[i].before << ")' = " << steps[i].after << std::endl;
    }

    std::cout << std::endl << "Final derivative: ";
    symDeriv->print(std::cout);
    std::cout << std::endl;

    double x0 = 0.0;
    int degree = 0;
    std::cout << std::endl << "Enter x_0 and degree:" << std::endl;
    if (!(std::cin >> x0 >> degree) or degree < 0) {
        std::cout << "Error: Invalid input format!" << std::endl;
        return 1;
    }

    double fx0 = parser.eval(x0);
    double dfx0 = parser.derivative(x0);
    double tx0 = parser.taylorEval(x0, degree, x0 + 0.1);

    std::cout << "f(x0) = " << fx0 << std::endl;
    std::cout << "f'(x0) = " << dfx0 << std::endl;
    std::cout << "Taylor(x0 + 0.1) = " << tx0 << std::endl;

    LatexReport report("tree.tex");
    report.open();
    report.writeFunction(line);
    report.writeDerivativeProcess(steps, symDeriv.get());
    report.writeTaylor(x0, degree, fx0, dfx0);
    report.writePlot(parser, x0);
    report.close();

    return 0;
}