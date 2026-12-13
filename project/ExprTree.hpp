#pragma once

#include <memory>
#include <ostream>
#include <string>
#include <vector>

enum class OpType {
    Add,
    Sub,
    Mul,
    Div,
    Pow,
    Sin,
    Cos,
    Tg,
    Ctg,
    Arcsin,
    Arccos,
    Arctg,
    Arcctg,
    Sh,
    Ch,
    Th,
    Cth,
    Ln,
    Exp
};

enum class NodeType {
    Num,
    Var,
    Op
};

struct DiffStepRecord {
    std::string rule;
    std::string before;
    std::string after;
};

struct Node {
    NodeType type = NodeType::Num;
    double num = 0.0;
    int var = 0;
    OpType op = OpType::Add;

    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    virtual ~Node() = default;
    std::unique_ptr<Node> clone() const;
    virtual void print(std::ostream& os) const;
};

using NodePtr = std::unique_ptr<Node>;

NodePtr makeNum(double value);
NodePtr makeVar(int varIndex = 0);
NodePtr makeOp(OpType opType, NodePtr lhs, NodePtr rhs);

int getOpPriority(OpType op);
bool isSameTree(const Node* a, const Node* b);

std::string nodeToString(const Node* node);
NodePtr simplifyTree(NodePtr root);
NodePtr diffExprWithTrace(const Node* node, std::vector<DiffStepRecord>& steps);
NodePtr diffExpr(const Node* node);