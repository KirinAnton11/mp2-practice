#include <iostream>
#include <locale>
#include <string>
#include <vector>
#include <utility>
#include "stack.h"
#include "postfix_form.h"

int main()
{
    setlocale(LC_ALL, "Russian");
    try
    {
        std::cout << "Введите арифметическое выражение: ";
        std::string input;
        std::getline(std::cin, input);

        TPostfixExpression expr(input);

        std::vector<std::pair<char, double>> operands;
        expr.SetOperandValue(operands);

        double result = expr.Calculate(operands);

        std::cout << "\nИнфиксная форма: " << expr.GetInfix() << "\n";
        std::cout << "Постфиксная форма: " << expr.GetPostfix() << "\n";
        std::cout << "Результат вычисления: " << result << "\n";
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << "\n";
    }

    return 0;
}