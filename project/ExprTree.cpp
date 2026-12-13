#include "ExprTree.hpp"

#include <cmath>
#include <sstream>
#include <utility>

namespace {

bool isUnaryFunc(OpType op) {
    switch (op) {
        case OpType::Sin:
        case OpType::Cos:
        case OpType::Tg:
        case OpType::Ctg:
        case OpType::Arcsin:
        case OpType::Arccos:
        case OpType::Arctg:
        case OpType::Arcctg:
        case OpType::Sh:
        case OpType::Ch:
        case OpType::Th:
        case OpType::Cth:
        case OpType::Ln:
        case OpType::Exp:
            return true;
        default:
            return false;
    }
}

}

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
    if (left != nullptr) {
        copy->left = left->clone();
    }
    if (right != nullptr) {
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
        case OpType::Pow: return 4;
        default:          return isUnaryFunc(op) ? 5 : 0;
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

    if (isUnaryFunc(op)) {
        switch (op) {
            case OpType::Sin:    os << "sin(";    break;
            case OpType::Cos:    os << "cos(";    break;
            case OpType::Tg:     os << "tg(";     break;
            case OpType::Ctg:    os << "ctg(";    break;
            case OpType::Arcsin: os << "arcsin("; break;
            case OpType::Arccos: os << "arccos("; break;
            case OpType::Arctg:  os << "arctg(";  break;
            case OpType::Arcctg: os << "arcctg("; break;
            case OpType::Sh:     os << "sh(";     break;
            case OpType::Ch:     os << "ch(";     break;
            case OpType::Th:     os << "th(";     break;
            case OpType::Cth:    os << "cth(";    break;
            case OpType::Exp:    os << "exp(";    break;
            case OpType::Ln:     os << "ln(";     break;
            default: break;
        }
        if (right != nullptr) {
            right->print(os);
        }
        os << ")";
        return;
    }

    if (op == OpType::Mul and left != nullptr and left->type == NodeType::Num and
        left->num == -1.0 and right != nullptr) {
        bool needParen = (right->type == NodeType::Op) and
                         (getOpPriority(right->op) < getOpPriority(OpType::Mul));
        os << "-";
        if (needParen) {
            os << "(";
        }
        right->print(os);
        if (needParen) {
            os << ")";
        }
        return;
    }

    int prio = getOpPriority(op);
    bool leftParen = (left != nullptr) and (left->type == NodeType::Op) and
                     (getOpPriority(left->op) < prio);
    if (leftParen) {
        os << "(";
    }
    if (left != nullptr) {
        left->print(os);
    }
    if (leftParen) {
        os << ")";
    }

    switch (op) {
        case OpType::Add: os << " + "; break;
        case OpType::Sub: os << " - "; break;
        case OpType::Mul: os << " * "; break;
        case OpType::Div: os << " / "; break;
        case OpType::Pow: os << " ^ "; break;
        default: break;
    }

    bool rightParen = (right != nullptr) and (right->type == NodeType::Op) and
                      (getOpPriority(right->op) < prio or
                       (getOpPriority(right->op) == prio and
                        (op == OpType::Sub or op == OpType::Div)));
    if (rightParen) {
        os << "(";
    }
    if (right != nullptr) {
        right->print(os);
    }
    if (rightParen) {
        os << ")";
    }
}

bool isSameTree(const Node* a, const Node* b) {
    if (a == b) {
        return true;
    }
    if (a == nullptr or b == nullptr or a->type != b->type) {
        return false;
    }
    if (a->type == NodeType::Num) {
        return a->num == b->num;
    }
    if (a->type == NodeType::Var) {
        return a->var == b->var;
    }
    return a->op == b->op and
           isSameTree(a->left.get(), b->left.get()) and
           isSameTree(a->right.get(), b->right.get());
}

std::string nodeToString(const Node* node) {
    if (node == nullptr) {
        return "";
    }
    std::ostringstream oss;
    node->print(oss);
    return oss.str();
}

namespace {

NodePtr foldOnce(NodePtr node, bool& changed) {
    if (node == nullptr or node->type != NodeType::Op) {
        return node;
    }

    if (isUnaryFunc(node->op)) {
        return node;
    }

    if (node->left == nullptr or node->right == nullptr) {
        return node;
    }

    if (node->op == OpType::Add and isSameTree(node->left.get(), node->right.get())) {
        changed = true;
        return makeOp(OpType::Mul, makeNum(2.0), std::move(node->left));
    }

    if (node->left->type == NodeType::Num and node->right->type == NodeType::Num) {
        double a = node->left->num;
        double b = node->right->num;
        double r = 0.0;
        switch (node->op) {
            case OpType::Add: r = a + b; break;
            case OpType::Sub: r = a - b; break;
            case OpType::Mul: r = a * b; break;
            case OpType::Div:
                if (std::fabs(b) < 1e-12) {
                    return node;
                }
                r = a / b;
                break;
            case OpType::Pow:
                if (a < 0.0 and std::floor(b) != b) {
                    return node;
                }
                r = std::pow(a, b);
                if (!std::isfinite(r)) {
                    return node;
                }
                break;
            default:
                return node;
        }
        changed = true;
        return makeNum(r);
    }

    bool r0 = (node->right->type == NodeType::Num and node->right->num == 0.0);
    bool l0 = (node->left->type  == NodeType::Num and node->left->num  == 0.0);
    bool r1 = (node->right->type == NodeType::Num and node->right->num == 1.0);
    bool l1 = (node->left->type  == NodeType::Num and node->left->num  == 1.0);

    if (node->op == OpType::Add and (r0 or l0)) {
        changed = true;
        return r0 ? std::move(node->left) : std::move(node->right);
    }

    if (node->op == OpType::Sub and r0) {
        changed = true;
        return std::move(node->left);
    }

    if (node->op == OpType::Sub and isSameTree(node->left.get(), node->right.get())) {
        changed = true;
        return makeNum(0.0);
    }

    if (node->op == OpType::Mul and (r1 or l1)) {
        changed = true;
        return r1 ? std::move(node->left) : std::move(node->right);
    }

    if (node->op == OpType::Mul and (r0 or l0)) {
        changed = true;
        return makeNum(0.0);
    }

    if (node->op == OpType::Mul and node->left->type == NodeType::Num and
        node->right->type == NodeType::Op and node->right->op == OpType::Mul and
        node->right->left != nullptr and node->right->left->type == NodeType::Num) {
        changed = true;
        double combined = node->left->num * node->right->left->num;
        return makeOp(OpType::Mul, makeNum(combined), std::move(node->right->right));
    }

    if (node->op == OpType::Div and r1) {
        changed = true;
        return std::move(node->left);
    }

    if (node->op == OpType::Div and l0) {
        changed = true;
        return makeNum(0.0);
    }

    if (node->op == OpType::Pow and r1) {
        changed = true;
        return std::move(node->left);
    }

    if (node->op == OpType::Pow and (r0 or l1)) {
        changed = true;
        return makeNum(1.0);
    }

    return node;
}

NodePtr foldPass(NodePtr node, bool& changed) {
    if (node == nullptr) {
        return nullptr;
    }
    if (node->type != NodeType::Op) {
        return node;
    }

    if (node->left != nullptr) {
        node->left = foldPass(std::move(node->left), changed);
    }
    if (node->right != nullptr) {
        node->right = foldPass(std::move(node->right), changed);
    }

    return foldOnce(std::move(node), changed);
}

} // namespace

NodePtr simplifyTree(NodePtr root) {
    if (root == nullptr) {
        return nullptr;
    }

    bool changed = true;
    while (changed) {
        changed = false;
        root = foldPass(std::move(root), changed);
    }
    return root;
}

NodePtr diffExprWithTrace(const Node* node, std::vector<DiffStepRecord>& steps) {
    if (node == nullptr) {
        return nullptr;
    }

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
                    auto t1 = makeOp(OpType::Mul, std::move(dl), (R != nullptr) ? R->clone() : nullptr);
                    auto t2 = makeOp(OpType::Mul, std::move(dr), (L != nullptr) ? L->clone() : nullptr);
                    raw = makeOp(OpType::Add, std::move(t1), std::move(t2));
                    break;
                }

                case OpType::Div: {
                    ruleName = "(u / v)' = (u' * v - u * v') / (v * v)";
                    auto dl = diffExprWithTrace(L, steps);
                    auto dr = diffExprWithTrace(R, steps);
                    auto numLeft  = makeOp(OpType::Mul, std::move(dl), (R != nullptr) ? R->clone() : nullptr);
                    auto numRight = makeOp(OpType::Mul, std::move(dr), (L != nullptr) ? L->clone() : nullptr);
                    auto num = makeOp(OpType::Sub, std::move(numLeft), std::move(numRight));
                    auto den = makeOp(OpType::Mul, (R != nullptr) ? R->clone() : nullptr,
                                                  (R != nullptr) ? R->clone() : nullptr);
                    raw = makeOp(OpType::Div, std::move(num), std::move(den));
                    break;
                }

                case OpType::Sin: {
                    ruleName = "(sin(u))' = cos(u) * u'";
                    auto dr = diffExprWithTrace(R, steps);
                    raw = makeOp(OpType::Mul,
                                 makeOp(OpType::Cos, nullptr, (R != nullptr) ? R->clone() : nullptr),
                                 std::move(dr));
                    break;
                }

                case OpType::Cos: {
                    ruleName = "(cos(u))' = -sin(u) * u'";
                    auto dr = diffExprWithTrace(R, steps);
                    auto sinNode = makeOp(OpType::Sin, nullptr, (R != nullptr) ? R->clone() : nullptr);
                    auto negSin = makeOp(OpType::Mul, makeNum(-1.0), std::move(sinNode));
                    raw = makeOp(OpType::Mul, std::move(negSin), std::move(dr));
                    break;
                }

                case OpType::Tg: {
                    ruleName = "(tg(u))' = u' / cos(u)^2";
                    auto dr = diffExprWithTrace(R, steps);
                    auto cosU = makeOp(OpType::Cos, nullptr, (R != nullptr) ? R->clone() : nullptr);
                    auto den = makeOp(OpType::Pow, std::move(cosU), makeNum(2.0));
                    raw = makeOp(OpType::Div, std::move(dr), std::move(den));
                    break;
                }

                case OpType::Ctg: {
                    ruleName = "(ctg(u))' = -u' / sin(u)^2";
                    auto dr = diffExprWithTrace(R, steps);
                    auto negDr = makeOp(OpType::Mul, makeNum(-1.0), std::move(dr));
                    auto sinU = makeOp(OpType::Sin, nullptr, (R != nullptr) ? R->clone() : nullptr);
                    auto den = makeOp(OpType::Pow, std::move(sinU), makeNum(2.0));
                    raw = makeOp(OpType::Div, std::move(negDr), std::move(den));
                    break;
                }

                case OpType::Arcsin: {
                    ruleName = "(arcsin(u))' = u' / (1 - u^2)^0.5";
                    auto dr = diffExprWithTrace(R, steps);
                    auto u2 = makeOp(OpType::Pow, (R != nullptr) ? R->clone() : nullptr, makeNum(2.0));
                    auto oneMinusU2 = makeOp(OpType::Sub, makeNum(1.0), std::move(u2));
                    auto den = makeOp(OpType::Pow, std::move(oneMinusU2), makeNum(0.5));
                    raw = makeOp(OpType::Div, std::move(dr), std::move(den));
                    break;
                }

                case OpType::Arccos: {
                    ruleName = "(arccos(u))' = -u' / (1 - u^2)^0.5";
                    auto dr = diffExprWithTrace(R, steps);
                    auto negDr = makeOp(OpType::Mul, makeNum(-1.0), std::move(dr));
                    auto u2 = makeOp(OpType::Pow, (R != nullptr) ? R->clone() : nullptr, makeNum(2.0));
                    auto oneMinusU2 = makeOp(OpType::Sub, makeNum(1.0), std::move(u2));
                    auto den = makeOp(OpType::Pow, std::move(oneMinusU2), makeNum(0.5));
                    raw = makeOp(OpType::Div, std::move(negDr), std::move(den));
                    break;
                }

                case OpType::Arctg: {
                    ruleName = "(arctg(u))' = u' / (1 + u^2)";
                    auto dr = diffExprWithTrace(R, steps);
                    auto u2 = makeOp(OpType::Pow, (R != nullptr) ? R->clone() : nullptr, makeNum(2.0));
                    auto den = makeOp(OpType::Add, makeNum(1.0), std::move(u2));
                    raw = makeOp(OpType::Div, std::move(dr), std::move(den));
                    break;
                }

                case OpType::Arcctg: {
                    ruleName = "(arcctg(u))' = -u' / (1 + u^2)";
                    auto dr = diffExprWithTrace(R, steps);
                    auto negDr = makeOp(OpType::Mul, makeNum(-1.0), std::move(dr));
                    auto u2 = makeOp(OpType::Pow, (R != nullptr) ? R->clone() : nullptr, makeNum(2.0));
                    auto den = makeOp(OpType::Add, makeNum(1.0), std::move(u2));
                    raw = makeOp(OpType::Div, std::move(negDr), std::move(den));
                    break;
                }

                case OpType::Sh: {
                    ruleName = "(sh(u))' = ch(u) * u'";
                    auto dr = diffExprWithTrace(R, steps);
                    raw = makeOp(OpType::Mul,
                                 makeOp(OpType::Ch, nullptr, (R != nullptr) ? R->clone() : nullptr),
                                 std::move(dr));
                    break;
                }

                case OpType::Ch: {
                    ruleName = "(ch(u))' = sh(u) * u'";
                    auto dr = diffExprWithTrace(R, steps);
                    raw = makeOp(OpType::Mul,
                                 makeOp(OpType::Sh, nullptr, (R != nullptr) ? R->clone() : nullptr),
                                 std::move(dr));
                    break;
                }

                case OpType::Th: {
                    ruleName = "(th(u))' = u' / ch(u)^2";
                    auto dr = diffExprWithTrace(R, steps);
                    auto chU = makeOp(OpType::Ch, nullptr, (R != nullptr) ? R->clone() : nullptr);
                    auto den = makeOp(OpType::Pow, std::move(chU), makeNum(2.0));
                    raw = makeOp(OpType::Div, std::move(dr), std::move(den));
                    break;
                }

                case OpType::Cth: {
                    ruleName = "(cth(u))' = -u' / sh(u)^2";
                    auto dr = diffExprWithTrace(R, steps);
                    auto negDr = makeOp(OpType::Mul, makeNum(-1.0), std::move(dr));
                    auto shU = makeOp(OpType::Sh, nullptr, (R != nullptr) ? R->clone() : nullptr);
                    auto den = makeOp(OpType::Pow, std::move(shU), makeNum(2.0));
                    raw = makeOp(OpType::Div, std::move(negDr), std::move(den));
                    break;
                }

                case OpType::Pow: {
                    if (R != nullptr and R->type == NodeType::Num) {
                        ruleName = "(u^n)' = n * u^(n-1) * u'";
                        double n = R->num;
                        auto du = diffExprWithTrace(L, steps);
                        auto powNode = makeOp(OpType::Pow, (L != nullptr) ? L->clone() : nullptr, makeNum(n - 1.0));
                        auto nPow = makeOp(OpType::Mul, makeNum(n), std::move(powNode));
                        raw = makeOp(OpType::Mul, std::move(nPow), std::move(du));
                    } else if (L != nullptr and L->type == NodeType::Num) {
                        ruleName = "(a^u)' = a^u * ln(a) * u'";
                        auto du = diffExprWithTrace(R, steps);
                        auto powAU = makeOp(OpType::Pow, L->clone(), (R != nullptr) ? R->clone() : nullptr);
                        auto lnA = makeOp(OpType::Ln, nullptr, L->clone());
                        auto aPowLn = makeOp(OpType::Mul, std::move(powAU), std::move(lnA));
                        raw = makeOp(OpType::Mul, std::move(aPowLn), std::move(du));
                    } else {
                        ruleName = "(u^v)' = u^v * (v' * ln(u) + v * u' / u)";
                        auto du = diffExprWithTrace(L, steps);
                        auto dv = diffExprWithTrace(R, steps);
                        auto lnU = makeOp(OpType::Ln, nullptr, (L != nullptr) ? L->clone() : nullptr);
                        auto term1 = makeOp(OpType::Mul, std::move(dv), std::move(lnU));
                        auto duOverU = makeOp(OpType::Div, std::move(du), (L != nullptr) ? L->clone() : nullptr);
                        auto term2 = makeOp(OpType::Mul, (R != nullptr) ? R->clone() : nullptr, std::move(duOverU));
                        auto sumTerms = makeOp(OpType::Add, std::move(term1), std::move(term2));
                        auto powUV = makeOp(OpType::Pow, (L != nullptr) ? L->clone() : nullptr,
                                                          (R != nullptr) ? R->clone() : nullptr);
                        raw = makeOp(OpType::Mul, std::move(powUV), std::move(sumTerms));
                    }
                    break;
                }

                case OpType::Ln: {
                    ruleName = "(ln(u))' = u' / u";
                    auto dr = diffExprWithTrace(R, steps);
                    raw = makeOp(OpType::Div, std::move(dr), (R != nullptr) ? R->clone() : nullptr);
                    break;
                }

                case OpType::Exp: {
                    ruleName = "(exp(u))' = exp(u) * u'";
                    auto dr = diffExprWithTrace(R, steps);
                    auto expNode = makeOp(OpType::Exp, nullptr, (R != nullptr) ? R->clone() : nullptr);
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

    if (raw == nullptr) {
        return nullptr;
    }
    NodePtr simplified = simplifyTree(std::move(raw));
    steps.push_back(DiffStepRecord{ruleName, beforeStr, nodeToString(simplified.get())});
    return simplified;
}

NodePtr diffExpr(const Node* node) {
    std::vector<DiffStepRecord> unused;
    return diffExprWithTrace(node, unused);
}