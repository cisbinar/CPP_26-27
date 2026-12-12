#include "Parser.hpp"

#include <cctype>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <utility>

namespace {

const char* skipSpaces(const char* s) {
    while (*s == ' ' or *s == '\t') {
        ++s;
    }
    return s;
}

bool evalExpr(const char*& s, double x, double& out);

bool evalPrimary(const char*& s, double x, double& out) {
    s = skipSpaces(s);

    if (*s == '+') {
        ++s;
        return evalPrimary(s, x, out);
    }

    if (*s == '-') {
        ++s;
        double val = 0.0;
        if (!evalPrimary(s, x, val)) {
            return false;
        }
        out = -val;
        return true;
    }

    if (*s == '(') {
        ++s;
        double val = 0.0;
        if (!evalExpr(s, x, val)) {
            return false;
        }
        s = skipSpaces(s);
        if (*s != ')') {
            return false;
        }
        ++s;
        out = val;
        return true;
    }

    if (std::isdigit(static_cast<unsigned char>(*s))) {
        char* end = nullptr;
        double num = std::strtod(s, &end);
        if (end == s) {
            return false;
        }
        s = end;
        out = num;
        return true;
    }

    if (std::isalpha(static_cast<unsigned char>(*s))) {
        const char* start = s;
        while (std::isalpha(static_cast<unsigned char>(*s))) {
            ++s;
        }
        std::size_t len = static_cast<std::size_t>(s - start);

        if (len == 1 and *start == 'x') {
            if (*s == '0') {
                ++s;
            }
            out = x;
            return true;
        }

        double arg = 0.0;
        if (!evalPrimary(s, x, arg)) {
            return false;
        }

        if (len == 3 and std::strncmp(start, "sin", 3) == 0) {
            out = std::sin(arg);
            return true;
        }
        if (len == 3 and std::strncmp(start, "cos", 3) == 0) {
            out = std::cos(arg);
            return true;
        }
        if (len == 3 and std::strncmp(start, "exp", 3) == 0) {
            out = std::exp(arg);
            return true;
        }
        if (len == 2 and std::strncmp(start, "ln", 2) == 0) {
            if (arg <= 0.0) {
                return false;
            }
            out = std::log(arg);
            return true;
        }
        return false;
    }

    return false;
}

bool evalPower(const char*& s, double x, double& out) {
    double base = 0.0;
    if (!evalPrimary(s, x, base)) {
        return false;
    }
    s = skipSpaces(s);
    if (*s == '^') {
        ++s;
        double expVal = 0.0;
        if (!evalPower(s, x, expVal)) {
            return false;
        }
        if (base < 0.0 and std::floor(expVal) != expVal) {
            return false;
        }
        out = std::pow(base, expVal);
        return std::isfinite(out);
    }
    out = base;
    return true;
}

bool evalTerm(const char*& s, double x, double& out) {
    double acc = 0.0;
    if (!evalPower(s, x, acc)) {
        return false;
    }
    s = skipSpaces(s);
    while (*s == '*' or *s == '/') {
        char op = *s++;
        double rhs = 0.0;
        if (!evalPower(s, x, rhs)) {
            return false;
        }
        if (op == '*') {
            acc *= rhs;
        } else {
            if (std::fabs(rhs) < 1e-12) {
                return false;
            }
            acc /= rhs;
        }
        s = skipSpaces(s);
    }
    out = acc;
    return true;
}

bool evalExpr(const char*& s, double x, double& out) {
    double acc = 0.0;
    if (!evalTerm(s, x, acc)) {
        return false;
    }
    s = skipSpaces(s);
    while (*s == '+' or *s == '-') {
        char op = *s++;
        double rhs = 0.0;
        if (!evalTerm(s, x, rhs)) {
            return false;
        }
        if (op == '+') {
            acc += rhs;
        } else {
            acc -= rhs;
        }
        s = skipSpaces(s);
    }
    out = acc;
    return true;
}

std::string buildPgfExpr(const char*& s, bool& ok);

std::string buildPgfPrimary(const char*& s, bool& ok) {
    s = skipSpaces(s);

    if (*s == '+') {
        ++s;
        return buildPgfPrimary(s, ok);
    }

    if (*s == '-') {
        ++s;
        std::string inner = buildPgfPrimary(s, ok);
        if (!ok) {
            return "";
        }
        return "(-1 * " + inner + ")";
    }

    if (*s == '(') {
        ++s;
        std::string inner = buildPgfExpr(s, ok);
        if (!ok) {
            return "";
        }
        s = skipSpaces(s);
        if (*s != ')') {
            ok = false;
            return "";
        }
        ++s;
        return "(" + inner + ")";
    }

    if (std::isdigit(static_cast<unsigned char>(*s))) {
        char* end = nullptr;
        double num = std::strtod(s, &end);
        if (end == s) {
            ok = false;
            return "";
        }
        s = end;
        return std::to_string(num);
    }

    if (std::isalpha(static_cast<unsigned char>(*s))) {
        const char* start = s;
        while (std::isalpha(static_cast<unsigned char>(*s))) {
            ++s;
        }
        std::size_t len = static_cast<std::size_t>(s - start);

        if (len == 1 and *start == 'x') {
            if (*s == '0') {
                ++s;
            }
            return "x";
        }

        std::string arg = buildPgfPrimary(s, ok);
        if (!ok) {
            return "";
        }

        if (len == 3 and std::strncmp(start, "sin", 3) == 0) {
            return "sin(" + arg + ")";
        }
        if (len == 3 and std::strncmp(start, "cos", 3) == 0) {
            return "cos(" + arg + ")";
        }
        if (len == 3 and std::strncmp(start, "exp", 3) == 0) {
            return "exp(" + arg + ")";
        }
        if (len == 2 and std::strncmp(start, "ln", 2) == 0) {
            return "ln(" + arg + ")";
        }

        ok = false;
        return "";
    }

    ok = false;
    return "";
}

std::string buildPgfPower(const char*& s, bool& ok) {
    std::string base = buildPgfPrimary(s, ok);
    if (!ok) {
        return "";
    }
    s = skipSpaces(s);
    if (*s == '^') {
        ++s;
        std::string pw = buildPgfPower(s, ok);
        if (!ok) {
            return "";
        }
        return "(" + base + ")^(" + pw + ")";
    }
    return base;
}

std::string buildPgfTerm(const char*& s, bool& ok) {
    std::string acc = buildPgfPower(s, ok);
    if (!ok) {
        return "";
    }
    s = skipSpaces(s);
    while (*s == '*' or *s == '/') {
        char op = *s++;
        std::string rhs = buildPgfPower(s, ok);
        if (!ok) {
            return "";
        }
        if (op == '*') {
            acc = "(" + acc + ") * (" + rhs + ")";
        } else {
            acc = "(" + acc + ") / (" + rhs + ")";
        }
        s = skipSpaces(s);
    }
    return acc;
}

std::string buildPgfExpr(const char*& s, bool& ok) {
    std::string acc = buildPgfTerm(s, ok);
    if (!ok) {
        return "";
    }
    s = skipSpaces(s);
    while (*s == '+' or *s == '-') {
        char op = *s++;
        std::string rhs = buildPgfTerm(s, ok);
        if (!ok) {
            return "";
        }
        if (op == '+') {
            acc = "(" + acc + ") + (" + rhs + ")";
        } else {
            acc = "(" + acc + ") - (" + rhs + ")";
        }
        s = skipSpaces(s);
    }
    return acc;
}

struct ParseNodeResult {
    NodePtr node;
    const char* pos = nullptr;
};

ParseNodeResult parseTreeExpr(const char* s);

ParseNodeResult parseTreePrimary(const char* s) {
    s = skipSpaces(s);

    if (*s == '+') {
        return parseTreePrimary(s + 1);
    }
    if (*s == '-') {
        ParseNodeResult r = parseTreePrimary(s + 1);
        if (r.node == nullptr) {
            return r;
        }
        return {makeOp(OpType::Mul, makeNum(-1.0), std::move(r.node)), r.pos};
    }
    if (*s == '(') {
        ParseNodeResult r = parseTreeExpr(s + 1);
        if (r.node == nullptr) {
            return r;
        }
        r.pos = skipSpaces(r.pos);
        if (*r.pos != ')') {
            return {nullptr, r.pos};
        }
        return {std::move(r.node), r.pos + 1};
    }
    if (std::isdigit(static_cast<unsigned char>(*s))) {
        char* end = nullptr;
        double num = std::strtod(s, &end);
        if (end == s) {
            return {nullptr, s};
        }
        return {makeNum(num), end};
    }
    if (std::isalpha(static_cast<unsigned char>(*s))) {
        const char* start = s;
        while (std::isalpha(static_cast<unsigned char>(*s))) {
            ++s;
        }
        std::size_t len = static_cast<std::size_t>(s - start);
        if (len == 1 and *start == 'x') {
            if (*s == '0') {
                ++s;
            }
            return {makeVar(0), s};
        }
        ParseNodeResult arg = parseTreePrimary(s);
        if (arg.node == nullptr) {
            return arg;
        }
        if (len == 3 and std::strncmp(start, "sin", 3) == 0) {
            return {makeOp(OpType::Sin, nullptr, std::move(arg.node)), arg.pos};
        }
        if (len == 3 and std::strncmp(start, "cos", 3) == 0) {
            return {makeOp(OpType::Cos, nullptr, std::move(arg.node)), arg.pos};
        }
        if (len == 3 and std::strncmp(start, "exp", 3) == 0) {
            return {makeOp(OpType::Exp, nullptr, std::move(arg.node)), arg.pos};
        }
        if (len == 2 and std::strncmp(start, "ln", 2) == 0) {
            return {makeOp(OpType::Ln, nullptr, std::move(arg.node)), arg.pos};
        }
        return {nullptr, arg.pos};
    }
    return {nullptr, s};
}

ParseNodeResult parseTreePower(const char* s) {
    ParseNodeResult r = parseTreePrimary(s);
    if (r.node == nullptr) {
        return r;
    }
    r.pos = skipSpaces(r.pos);
    if (*r.pos == '^') {
        ++r.pos;
        ParseNodeResult r2 = parseTreePower(r.pos);
        if (r2.node == nullptr) {
            return {nullptr, r2.pos};
        }
        return {makeOp(OpType::Pow, std::move(r.node), std::move(r2.node)), r2.pos};
    }
    return r;
}

ParseNodeResult parseTreeTerm(const char* s) {
    ParseNodeResult r = parseTreePower(s);
    if (r.node == nullptr) {
        return r;
    }
    r.pos = skipSpaces(r.pos);
    while (*r.pos == '*' or *r.pos == '/') {
        char op = *r.pos++;
        ParseNodeResult r2 = parseTreePower(r.pos);
        if (r2.node == nullptr) {
            return {nullptr, r2.pos};
        }
        OpType kind = (op == '*') ? OpType::Mul : OpType::Div;
        r.node = makeOp(kind, std::move(r.node), std::move(r2.node));
        r.pos = skipSpaces(r2.pos);
    }
    return r;
}

ParseNodeResult parseTreeExpr(const char* s) {
    ParseNodeResult r = parseTreeTerm(s);
    if (r.node == nullptr) {
        return r;
    }
    r.pos = skipSpaces(r.pos);
    while (*r.pos == '+' or *r.pos == '-') {
        char op = *r.pos++;
        ParseNodeResult r2 = parseTreeTerm(r.pos);
        if (r2.node == nullptr) {
            return {nullptr, r2.pos};
        }
        OpType kind = (op == '+') ? OpType::Add : OpType::Sub;
        r.node = makeOp(kind, std::move(r.node), std::move(r2.node));
        r.pos = skipSpaces(r2.pos);
    }
    return r;
}

} // namespace

ExpressionParser::ExpressionParser(std::string expr)
    : expr_(std::move(expr)), valid_(false) {
    if (expr_.empty()) {
        valid_ = false;
        return;
    }
    const char* p = expr_.c_str();
    double dummy = 0.0;
    if (!evalExpr(p, 1.0, dummy)) {
        valid_ = false;
        return;
    }
    p = skipSpaces(p);
    valid_ = (*p == '\0');
}

bool ExpressionParser::isValid() const {
    return valid_;
}

double ExpressionParser::eval(double x) const {
    if (!valid_) {
        return NAN;
    }
    const char* p = expr_.c_str();
    double res = 0.0;
    if (!evalExpr(p, x, res)) {
        return NAN;
    }
    p = skipSpaces(p);
    return (*p == '\0') ? res : NAN;
}

double ExpressionParser::derivative(double x) const {
    const double h = 1e-6;
    double f1 = eval(x + h);
    double f2 = eval(x - h);
    if (!std::isfinite(f1) or !std::isfinite(f2)) {
        return NAN;
    }
    return (f1 - f2) / (2.0 * h);
}

double ExpressionParser::taylorEval(double x0, int degree, double x) const {
    if (!valid_ or degree < 0) {
        return NAN;
    }
    double sum = eval(x0);
    if (!std::isfinite(sum)) {
        return NAN;
    }

    const double h = 1e-4;
    double factorial = 1.0;
    double dxPower = 1.0;
    double dx = x - x0;

    auto nthDeriv = [&](int order) {
        struct Local {
            const ExpressionParser* self;
            double step;
            double calc(int k, double pt) const {
                if (k == 0) {
                    return self->eval(pt);
                }
                return (calc(k - 1, pt + step) - calc(k - 1, pt - step)) / (2.0 * step);
            }
        } helper{this, h};
        return helper.calc(order, x0);
    };

    for (int k = 1; k <= degree; ++k) {
        factorial *= static_cast<double>(k);
        dxPower *= dx;
        double dk = nthDeriv(k);
        if (!std::isfinite(dk)) {
            return NAN;
        }
        sum += (dk / factorial) * dxPower;
    }

    return sum;
}

NodePtr ExpressionParser::buildSymbolicDerivative(std::vector<DiffStepRecord>& steps) const {
    steps.clear();
    if (!valid_) {
        return nullptr;
    }
    ParseNodeResult parsed = parseTreeExpr(expr_.c_str());
    if (parsed.node == nullptr) {
        return nullptr;
    }
    const char* tail = skipSpaces(parsed.pos);
    if (*tail != '\0') {
        return nullptr;
    }

    NodePtr simplifiedOrig = simplifyTree(std::move(parsed.node));
    return diffExprWithTrace(simplifiedOrig.get(), steps);
}

std::string ExpressionParser::toPgfPlot() const {
    if (!valid_) {
        return "";
    }
    const char* p = expr_.c_str();
    bool ok = true;
    std::string res = buildPgfExpr(p, ok);
    p = skipSpaces(p);
    if (!ok or *p != '\0') {
        return "";
    }
    return res;
}