#include "ExprTree.hpp"

#include <cmath>
#include <sstream>
#include <utility>

NodePtr makeNum(double value) {
    auto n = std::make_unique<Node>();
    n->type = NodeType::Num;
    n->num = value;
    return n;
}

NodePtr makeVar(int varIndex) {
    auto n = std::make_unique<Node>();
    n->type = NodeType::Var;
    n->var = varIndex;
    return n;
}

NodePtr makeOp(OpType opType, NodePtr lhs, NodePtr rhs) {
    auto n = std::make_unique<Node>();
    n->type = NodeType::Op;
    n->op = opType;
    n->left = std::move(lhs);
    n->right = std::move(rhs);
    return n;
}

NodePtr Node::clone() const {
    auto copy = std::make_unique<Node>();
    copy->type = type;
    copy->num = num;
    copy->var = var;
    copy->op = op;
    if (left) {
        copy->left = left->clone();
    }
    if (right) {
        copy->right = right->clone();
    }
    return copy;
}

int getOpPriority(OpType op) {
    switch (op) {
        case OpType::Add:
        case OpType::Sub: return 1;
        case OpType::Mul:
        case OpType::Div: return 2;
        case OpType::Sin:
        case OpType::Cos: return 3;
        case OpType::Pow: return 4;
        case OpType::Ln:
        case OpType::Exp: return 5;
        default:          return 0;
    }
}

void Node::print(std::ostream& os) const {
    if (type == NodeType::Num) {
        os << num;
        return;
    }
    if (type == NodeType::Var) {
        os << "x";
        return;
    }

    if (op == OpType::Sin || op == OpType::Cos || op == OpType::Exp || op == OpType::Ln) {
        switch (op) {
            case OpType::Sin: os << "sin("; break;
            case OpType::Cos: os << "cos("; break;
            case OpType::Exp: os << "exp("; break;
            case OpType::Ln:  os << "ln(";  break;
            default: break;
        }
        if (right) {
            right->print(os);
        }
        os << ")";
        return;
    }

    if (op == OpType::Mul && left && left->type == NodeType::Num && left->num == -1.0 && right) {
        bool needParen = (right->type == NodeType::Op) &&
                         (getOpPriority(right->op) < getOpPriority(OpType::Mul));
        os << "-";
        if (needParen) os << "(";
        right->print(os);
        if (needParen) os << ")";
        return;
    }

    int prio = getOpPriority(op);
    bool leftParen = left && (left->type == NodeType::Op) &&
                     (getOpPriority(left->op) < prio);
    if (leftParen) os << "(";
    if (left) left->print(os);
    if (leftParen) os << ")";

    switch (op) {
        case OpType::Add: os << " + "; break;
        case OpType::Sub: os << " - "; break;
        case OpType::Mul: os << " * "; break;
        case OpType::Div: os << " / "; break;
        case OpType::Pow: os << " ^ "; break;
        default: break;
    }

    bool rightParen = right && (right->type == NodeType::Op) &&
                      (getOpPriority(right->op) < prio ||
                       (getOpPriority(right->op) == prio &&
                        (op == OpType::Sub || op == OpType::Div)));
    if (rightParen) os << "(";
    if (right) right->print(os);
    if (rightParen) os << ")";
}

bool isSameTree(const Node* a, const Node* b) {
    if (a == b) return true;
    if (!a || !b || a->type != b->type) return false;
    if (a->type == NodeType::Num) return a->num == b->num;
    if (a->type == NodeType::Var) return a->var == b->var;
    return a->op == b->op &&
           isSameTree(a->left.get(), b->left.get()) &&
           isSameTree(a->right.get(), b->right.get());
}

std::string nodeToString(const Node* node) {
    if (!node) return "";
    std::ostringstream oss;
    node->print(oss);
    return oss.str();
}

namespace {

NodePtr foldOnce(NodePtr node, bool& changed) {
    if (!node || node->type != NodeType::Op) return node;

    if (node->op == OpType::Sin || node->op == OpType::Cos ||
        node->op == OpType::Ln  || node->op == OpType::Exp) {
        return node;
    }

    if (!node->left || !node->right) return node;

    if (node->op == OpType::Add && isSameTree(node->left.get(), node->right.get())) {
        changed = true;
        return makeOp(OpType::Mul, makeNum(2.0), std::move(node->left));
    }

    if (node->left->type == NodeType::Num && node->right->type == NodeType::Num) {
        double a = node->left->num;
        double b = node->right->num;
        double r = 0.0;
        switch (node->op) {
            case OpType::Add: r = a + b; break;
            case OpType::Sub: r = a - b; break;
            case OpType::Mul: r = a * b; break;
            case OpType::Div:
                if (std::fabs(b) < 1e-12) return node;
                r = a / b;
                break;
            case OpType::Pow:
                if (a < 0.0 && std::floor(b) != b) return node;
                r = std::pow(a, b);
                if (!std::isfinite(r)) return node;
                break;
            default:
                return node;
        }
        changed = true;
        return makeNum(r);
    }

    bool r0 = node->right->type == NodeType::Num && node->right->num == 0.0;
    bool l0 = node->left->type  == NodeType::Num && node->left->num  == 0.0;
    bool r1 = node->right->type == NodeType::Num && node->right->num == 1.0;
    bool l1 = node->left->type  == NodeType::Num && node->left->num  == 1.0;

    if (node->op == OpType::Add && (r0 || l0)) {
        changed = true;
        return r0 ? std::move(node->left) : std::move(node->right);
    }

    if (node->op == OpType::Sub && r0) {
        changed = true;
        return std::move(node->left);
    }

    if (node->op == OpType::Sub && isSameTree(node->left.get(), node->right.get())) {
        changed = true;
        return makeNum(0.0);
    }

    if (node->op == OpType::Mul && (r1 || l1)) {
        changed = true;
        return r1 ? std::move(node->left) : std::move(node->right);
    }

    if (node->op == OpType::Mul && (r0 || l0)) {
        changed = true;
        return makeNum(0.0);
    }

    if (node->op == OpType::Mul && node->left->type == NodeType::Num &&
        node->right->type == NodeType::Op && node->right->op == OpType::Mul &&
        node->right->left && node->right->left->type == NodeType::Num) {
        changed = true;
        double combined = node->left->num * node->right->left->num;
        return makeOp(OpType::Mul, makeNum(combined), std::move(node->right->right));
    }

    if (node->op == OpType::Div && r1) {
        changed = true;
        return std::move(node->left);
    }

    if (node->op == OpType::Div && l0) {
        changed = true;
        return makeNum(0.0);
    }

    if (node->op == OpType::Pow && r1) {
        changed = true;
        return std::move(node->left);
    }

    if (node->op == OpType::Pow && (r0 || l1)) {
        changed = true;
        return makeNum(1.0);
    }

    return node;
}

NodePtr foldPass(NodePtr node, bool& changed) {
    if (!node) return nullptr;
    if (node->type != NodeType::Op) return node;

    if (node->left) {
        node->left = foldPass(std::move(node->left), changed);
    }
    if (node->right) {
        node->right = foldPass(std::move(node->right), changed);
    }

    return foldOnce(std::move(node), changed);
}

} // namespace

NodePtr simplifyTree(NodePtr root) {
    if (!root) return nullptr;

    bool changed = true;
    while (changed) {
        changed = false;
        root = foldPass(std::move(root), changed);
    }
    return root;
}

NodePtr diffExprWithTrace(const Node* node, std::vector<DiffStepRecord>& steps) {
    if (!node) return nullptr;

    std::string beforeStr = nodeToString(node);
    std::string ruleName;
    NodePtr raw;

    switch (node->type) {
        case NodeType::Num:
            ruleName = "производная константы = 0";
            raw = makeNum(0.0);
            break;

        case NodeType::Var:
            ruleName = "производная x = 1";
            raw = makeNum(node->var == 0 ? 1.0 : 0.0);
            break;

        case NodeType::Op: {
            const Node* L = node->left.get();
            const Node* R = node->right.get();

            switch (node->op) {
                case OpType::Add:
                    ruleName = "(u + v)' = u' + v'";
                    raw = makeOp(OpType::Add, diffExprWithTrace(L, steps), diffExprWithTrace(R, steps));
                    break;

                case OpType::Sub:
                    ruleName = "(u - v)' = u' - v'";
                    raw = makeOp(OpType::Sub, diffExprWithTrace(L, steps), diffExprWithTrace(R, steps));
                    break;

                case OpType::Mul: {
                    ruleName = "(u * v)' = u' * v + u * v'";
                    auto dl = diffExprWithTrace(L, steps);
                    auto dr = diffExprWithTrace(R, steps);
                    auto t1 = makeOp(OpType::Mul, std::move(dl), R ? R->clone() : nullptr);
                    auto t2 = makeOp(OpType::Mul, std::move(dr), L ? L->clone() : nullptr);
                    raw = makeOp(OpType::Add, std::move(t1), std::move(t2));
                    break;
                }

                case OpType::Div: {
                    ruleName = "(u / v)' = (u' * v - u * v') / (v * v)";
                    auto dl = diffExprWithTrace(L, steps);
                    auto dr = diffExprWithTrace(R, steps);
                    auto numLeft  = makeOp(OpType::Mul, std::move(dl), R ? R->clone() : nullptr);
                    auto numRight = makeOp(OpType::Mul, std::move(dr), L ? L->clone() : nullptr);
                    auto num = makeOp(OpType::Sub, std::move(numLeft), std::move(numRight));
                    auto den = makeOp(OpType::Mul, R ? R->clone() : nullptr, R ? R->clone() : nullptr);
                    raw = makeOp(OpType::Div, std::move(num), std::move(den));
                    break;
                }

                case OpType::Sin: {
                    ruleName = "(sin(u))' = cos(u) * u'";
                    auto dr = diffExprWithTrace(R, steps);
                    raw = makeOp(OpType::Mul,
                                 makeOp(OpType::Cos, nullptr, R ? R->clone() : nullptr),
                                 std::move(dr));
                    break;
                }

                case OpType::Cos: {
                    ruleName = "(cos(u))' = -sin(u) * u'";
                    auto dr = diffExprWithTrace(R, steps);
                    auto sinNode = makeOp(OpType::Sin, nullptr, R ? R->clone() : nullptr);
                    auto negSin = makeOp(OpType::Mul, makeNum(-1.0), std::move(sinNode));
                    raw = makeOp(OpType::Mul, std::move(negSin), std::move(dr));
                    break;
                }

                case OpType::Pow: {
                    if (R && R->type == NodeType::Num) {
                        ruleName = "(u^n)' = n * u^(n-1) * u'";
                        double n = R->num;
                        auto du = diffExprWithTrace(L, steps);
                        auto powNode = makeOp(OpType::Pow, L ? L->clone() : nullptr, makeNum(n - 1.0));
                        auto nPow = makeOp(OpType::Mul, makeNum(n), std::move(powNode));
                        raw = makeOp(OpType::Mul, std::move(nPow), std::move(du));
                    } else {
                        ruleName = "(u^v)' = u^v * (v' * ln(u) + v * u' / u)";
                        auto du = diffExprWithTrace(L, steps);
                        auto dv = diffExprWithTrace(R, steps);
                        auto lnU = makeOp(OpType::Ln, nullptr, L ? L->clone() : nullptr);
                        auto term1 = makeOp(OpType::Mul, std::move(dv), std::move(lnU));
                        auto duOverU = makeOp(OpType::Div, std::move(du), L ? L->clone() : nullptr);
                        auto term2 = makeOp(OpType::Mul, R ? R->clone() : nullptr, std::move(duOverU));
                        auto sumTerms = makeOp(OpType::Add, std::move(term1), std::move(term2));
                        auto powUV = makeOp(OpType::Pow, L ? L->clone() : nullptr, R ? R->clone() : nullptr);
                        raw = makeOp(OpType::Mul, std::move(powUV), std::move(sumTerms));
                    }
                    break;
                }

                case OpType::Ln: {
                    ruleName = "(ln(u))' = u' / u";
                    auto dr = diffExprWithTrace(R, steps);
                    raw = makeOp(OpType::Div, std::move(dr), R ? R->clone() : nullptr);
                    break;
                }

                case OpType::Exp: {
                    ruleName = "(exp(u))' = exp(u) * u'";
                    auto dr = diffExprWithTrace(R, steps);
                    auto expNode = makeOp(OpType::Exp, nullptr, R ? R->clone() : nullptr);
                    raw = makeOp(OpType::Mul, std::move(expNode), std::move(dr));
                    break;
                }

                default:
                    return nullptr;
            }
            break;
        }

        default:
            return nullptr;
    }

    if (!raw) return nullptr;
    NodePtr simplified = simplifyTree(std::move(raw));
    steps.push_back(DiffStepRecord{ruleName, beforeStr, nodeToString(simplified.get())});
    return simplified;
}

NodePtr diffExpr(const Node* node) {
    std::vector<DiffStepRecord> unused;
    return diffExprWithTrace(node, unused);
}