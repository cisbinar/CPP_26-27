#include "Dump.hpp"

#include <cmath>
#include <fstream>
#include <sstream>
#include <utility>

LatexReport::LatexReport(std::string texPath)
    : texPath_(std::move(texPath)) {}

void LatexReport::open() {
    if (texPath_.empty()) {
        return;
    }
    std::ofstream out(texPath_);
    if (!out.is_open()) {
        return;
    }
    out << "\\documentclass[a4paper,12pt]{article}" << std::endl
        << "\\usepackage[utf8]{inputenc}" << std::endl
        << "\\usepackage[T2A]{fontenc}" << std::endl
        << "\\usepackage[russian]{babel}" << std::endl
        << "\\usepackage{amsmath, amssymb}" << std::endl
        << "\\usepackage{pgfplots}" << std::endl
        << "\\pgfplotsset{compat=1.18}" << std::endl
        << "\\usepackage{geometry}" << std::endl
        << "\\geometry{top=1.5cm, bottom=1.5cm, left=1.5cm, right=1.5cm}" << std::endl
        << "\\setlength{\\parindent}{0pt}" << std::endl << std::endl
        << "\\begin{document}" << std::endl << std::endl;
}

void LatexReport::writeFunction(std::string exprText) {
    if (texPath_.empty()) {
        return;
    }
    std::ofstream out(texPath_, std::ios::app);
    if (!out.is_open()) {
        return;
    }
    out << "\\section*{Исходная функция}" << std::endl
        << "\\[" << std::endl
        << exprText << std::endl
        << "\\]" << std::endl << std::endl;
}

void LatexReport::writeDerivativeProcess(std::vector<DiffStepRecord> steps,
                                         const Node* finalDeriv) {
    
    if (texPath_.empty()) {
        return;
    }
    std::ofstream out(texPath_, std::ios::app);
    if (!out.is_open()) {
        return;
    }

    out << "\\section*{Процесс вычисления производной}" << std::endl;
    for (size_t i = 0; i < steps.size(); ++i) {
        out << "\\textbf{Шаг " << (i + 1) << " (";
        if (!steps[i].rule.empty() and steps[i].rule[0] == '(') {
            out << "$" << steps[i].rule << "$";
        } else {
            out << steps[i].rule;
        }
        out << "):}" << std::endl
            << "\\[(" << steps[i].before << ")' = " << steps[i].after << "\\]" << std::endl << std::endl;
    }

    if (finalDeriv != nullptr) {
        std::ostringstream oss;
        finalDeriv->print(oss);
        out << "\\textbf{Итоговая производная:}" << std::endl
            << "\\[" << std::endl
            << oss.str() << std::endl
            << "\\]" << std::endl << std::endl;
    }
}

void LatexReport::writePlot(ExpressionParser parser, double x0) {
    if (texPath_.empty() or !parser.isValid()) {
        return;
    }
    std::ofstream out(texPath_, std::ios::app);
    if (!out.is_open()) {
        return;
    }

    double y0 = parser.eval(x0);
    double d0 = parser.derivative(x0);
    double xmin = x0 - 3.0;
    double xmax = x0 + 3.0;

    out << "\\section*{График функции и касательной}" << std::endl
        << "\\begin{center}" << std::endl
        << "\\begin{tikzpicture}" << std::endl
        << "\\begin{axis}[" << std::endl
        << "    width = 15cm," << std::endl
        << "    height = 10cm," << std::endl
        << "    axis lines = middle," << std::endl
        << "    xlabel = {$x$}, ylabel = {$y$}," << std::endl
        << "    xmin = " << xmin << ", xmax = " << xmax << ", grid = both," << std::endl
        << "    restrict y to domain = -30:30]" << std::endl;

    const int samples = 300;
    bool inSegment = false;
    for (int i = 0; i <= samples; ++i) {
        double x = xmin + (xmax - xmin) * i / samples;
        double y = parser.eval(x);
        bool ok = std::isfinite(y) and std::fabs(y) <= 30.0;

        if (ok) {
            if (!inSegment) {
                out << "    \\addplot[blue, very thick, no marks] coordinates {";
                inSegment = true;
            }
            out << "(" << x << ", " << y << ") ";
        } else if (inSegment) {
            out << "};" << std::endl;
            inSegment = false;
        }
    }
    if (inSegment) {
        out << "};" << std::endl;
    }

    if (std::isfinite(y0) and std::isfinite(d0)) {
        out << "    \\addplot[red, dashed, very thick, domain=" << xmin << ":" << xmax << "] "
            << "{" << y0 << " + " << d0 << "*(x - (" << x0 << "))};" << std::endl
            << "    \\addplot[only marks, mark=*, mark size=3pt, red] coordinates {("
            << x0 << ", " << y0 << ")};" << std::endl;
    }

    out << "\\end{axis}" << std::endl
        << "\\end{tikzpicture}" << std::endl
        << "\\end{center}" << std::endl << std::endl;
}

void LatexReport::writeTaylor(double x0, int degree, double valAtX0, double derivAtX0) {
    if (texPath_.empty()) {
        return;
    }
    std::ofstream out(texPath_, std::ios::app);
    if (!out.is_open()) {
        return;
    }
    out << "\\section*{Точка $x_0 = " << x0 << "$, степень $" << degree << "$}" << std::endl
        << "$f(x_0) = " << valAtX0 << "$, $f'(x_0) = " << derivAtX0 << "$" << std::endl << std::endl;
}

void LatexReport::close() {
    if (texPath_.empty()) {
        return;
    }
    std::ofstream out(texPath_, std::ios::app);
    if (!out.is_open()) {
        return;
    }
    out << "\\end{document}" << std::endl;
}