#include "postfix_form.h"
#include "stack.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

int TPostfixExpression::GetPriority(char op) const
{
    switch (op)
    {
    case '*':
    case '/':
        return 3;
    case '+':
    case '-':
        return 2;
    case ')':
        return 1;
    default:
        return 0;
    }
}

TPostfixExpression::TPostfixExpression(const std::string& expr) : infixExpr(expr)
{
    TStack<char> outStack(expr.size() + 1);
    TStack<char> opStack(expr.size() + 1);
    int bracketBalance = 0;

    for (char c : expr)
    {
        if (c == ' ')
            continue;
        else if (c >= 'A' && c <= 'Z')
        {
            outStack.push(c);
        }
        else if (c == '(')
        {
            opStack.push(c);
            bracketBalance++;
        }
        else if (c == ')')
        {
            bracketBalance--;
            if (bracketBalance < 0)
                throw std::runtime_error("Ошибка: лишняя закрывающая скобка ')'");

            while (!opStack.isEmpty() && opStack.Top() != '(')
            {
                outStack.push(opStack.Top());
                opStack.pop();
            }
            opStack.pop();
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/')
        {
            while (!opStack.isEmpty() && opStack.Top() != '(' && GetPriority(opStack.Top()) >= GetPriority(c))
            {
                outStack.push(opStack.Top());
                opStack.pop();
            }
            opStack.push(c);
        }
        else
        {
            throw std::runtime_error("Ошибка: недопустимый символ в выражении");
        }
    }

    if (bracketBalance != 0)
        throw std::runtime_error("Ошибка: несогласованные скобки");

    while (!opStack.isEmpty())
    {
        outStack.push(opStack.Top());
        opStack.pop();
    }

    while (!outStack.isEmpty())
    {
        postfixExpr = outStack.Top() + postfixExpr;
        outStack.pop();
    }
}

double TPostfixExpression::ReadValue(char name) const
{
    while (true)
    {
        std::cout << "Введите значение для операнда " << name << ": ";
        std::string line;
        std::getline(std::cin, line);
        std::istringstream iss(line);
        double val;
        char extra;
        if ((iss >> val) && !(iss >> extra))
            return val;
        std::cout << "Ошибка! Введите корректное число.\n";
    }
}

void TPostfixExpression::SetOperandValue(std::vector<std::pair<char, double>>& operands) const
{
    for (char c : postfixExpr)
    {
        if (c >= 'A' && c <= 'Z')
        {
            bool exists = false;
            for (const auto& op : operands)
            {
                if (op.first == c)
                {
                    exists = true;
                    break;
                }
            }
            if (exists)
                continue;

            double val = ReadValue(c);
            operands.push_back({ c, val });
        }
    }
}

double TPostfixExpression::Calculate(const std::vector<std::pair<char, double>>& operands) const
{
    if (postfixExpr.empty())
        throw std::runtime_error("Ошибка: выражение пустое");

    TStack<double> st(postfixExpr.size() + 1);

    for (char c : postfixExpr)
    {
        if (c >= 'A' && c <= 'Z')
        {
            double val = 0.0;
            bool found = false;
            for (const auto& p : operands)
            {
                if (p.first == c)
                {
                    val = p.second;
                    found = true;
                    break;
                }
            }

            if (!found)
                throw std::runtime_error("Ошибка: не задано значение операнда");
            st.push(val);
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/')
        {
            if (st.isEmpty())
                throw std::runtime_error("Ошибка: недостаточно операндов");
            double b = st.Top();
            st.pop();

            if (st.isEmpty())
                throw std::runtime_error("Ошибка: недостаточно операндов");
            double a = st.Top();
            st.pop();

            double res = 0.0;
            switch (c)
            {
            case '+': res = a + b; break;
            case '-': res = a - b; break;
            case '*': res = a * b; break;
            case '/':
                if (b == 0.0)
                    throw std::runtime_error("Ошибка: деление на ноль");
                res = a / b;
                break;
            }
            st.push(res);
        }
    }

    if (st.isEmpty())
        throw std::runtime_error("Ошибка вычисления");
    double result = st.Top();
    st.pop();

    if (!st.isEmpty())
        throw std::runtime_error("Ошибка: в стеке остались лишние операнды");

    return result;
}