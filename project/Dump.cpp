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
    out << "\\documentclass[a4paper,12pt]{article}\n"
        << "\\usepackage[utf8]{inputenc}\n"
        << "\\usepackage[T2A]{fontenc}\n"
        << "\\usepackage[russian]{babel}\n"
        << "\\usepackage{amsmath, amssymb}\n"
        << "\\usepackage{pgfplots}\n"
        << "\\pgfplotsset{compat=1.18}\n"
        << "\\usepackage{geometry}\n"
        << "\\geometry{top=1.5cm, bottom=1.5cm, left=1.5cm, right=1.5cm}\n\n"
        << "\\begin{document}\n\n";
}

void LatexReport::writeFunction(std::string exprText) {
    if (texPath_.empty()) {
        return;
    }
    std::ofstream out(texPath_, std::ios::app);
    if (!out.is_open()) {
        return;
    }
    out << "\\section*{Исходная функция}\n\\[\n"
        << exprText
        << "\n\\]\n\n";
}

void LatexReport::writeDerivativeProcess(const std::vector<DiffStepRecord>& steps,
                                         const Node* finalDeriv) {
    if (texPath_.empty()) {
        return;
    }
    std::ofstream out(texPath_, std::ios::app);
    if (!out.is_open()) {
        return;
    }

    out << "\\section*{Процесс вычисления производной}\n";
    for (size_t i = 0; i < steps.size(); ++i) {
        out << "\\textbf{Шаг " << (i + 1) << " (" << steps[i].rule << "):}\n"
            << "\\[\n(" << steps[i].before << ")' = " << steps[i].after << "\n\\]\n\n";
    }

    if (finalDeriv) {
        std::ostringstream oss;
        finalDeriv->print(oss);
        out << "\\textbf{Итоговая производная:}\n\\[\n"
            << oss.str()
            << "\n\\]\n\n";
    }
}

void LatexReport::writePlot(const ExpressionParser& parser, double x0) {
    if (texPath_.empty() || !parser.isValid()) {
        return;
    }
    std::ofstream out(texPath_, std::ios::app);
    if (!out.is_open()) {
        return;
    }
    std::string plotExpr = parser.toPgfPlot();
    if (!plotExpr.empty()) {
        out << "    \\addplot[blue, very thick] {" << plotExpr << "};\n";
    }

    double y0 = parser.eval(x0);
    double d0 = parser.derivative(x0);
    double xmin = x0 - 3.0;
    double xmax = x0 + 3.0;

    out << "\\section*{График касательной}\n"
        << "\\begin{center}\n"
        << "\\begin{tikzpicture}\n"
        << "\\begin{axis}[\n"
        << "    width = 15cm,\n"
        << "    height = 10cm,\n"
        << "    axis lines = middle,\n"
        << "    xlabel = {$x$}, ylabel = {$y$},\n"
        << "    domain = " << xmin << ":" << xmax << ", samples = 200, grid = both,\n"
        << "    restrict y to domain = -30:30]\n";

    if (std::isfinite(y0) && std::isfinite(d0)) {
        out << "    \\addplot[red, dashed, very thick, domain=" << xmin << ":" << xmax << "] "
            << "{" << y0 << " + " << d0 << "*(x - (" << x0 << "))};\n"
            << "    \\addplot[only marks, mark=*, mark size=3pt, red] coordinates {("
            << x0 << ", " << y0 << ")};\n";
    }

    out << "\\end{axis}\n"
        << "\\end{tikzpicture}\n"
        << "\\end{center}\n\n";
}

void LatexReport::writeTaylor(double x0, int degree, double valAtX0, double derivAtX0) {
    if (texPath_.empty()) {
        return;
    }
    std::ofstream out(texPath_, std::ios::app);
    if (!out.is_open()) {
        return;
    }
    out << "\\section*{Точка $x_0 = " << x0 << "$, степень $" << degree << "$}\n"
        << "$f(x_0) = " << valAtX0 << "$, $f'(x_0) = " << derivAtX0 << "$\n\n";
}

void LatexReport::close() {
    if (texPath_.empty()) {
        return;
    }
    std::ofstream out(texPath_, std::ios::app);
    if (!out.is_open()) {
        return;
    }
    out << "\\end{document}\n";
}