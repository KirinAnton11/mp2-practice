#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <utility>

using namespace std;

class TPostfixExpression
{
private:
    string infixExpr;
    string postfixExpr;

    int GetPriority(char op) const;
    double ReadValue(char name) const;

public:
    TPostfixExpression(const string& expr);
    string GetInfix() const { return infixExpr; }
    string GetPostfix() const { return postfixExpr; }
    void SetOperandValue(vector<pair<char, double>>& operands) const;
    double Calculate(const vector<pair<char, double>>& operands) const;
};
