#include <iostream>
#include <locale>
#include <string>
#include <vector>
#include <utility>
#include <stdexcept>
#include "stack.h"
#include "postfix_form.h"

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");
    try
    {
        cout << "Введите арифметическое выражение: ";
        string input;
        getline(cin, input);

        TPostfixExpression expr(input);

        vector<pair<char, double>> operands;
        expr.SetOperandValue(operands);

        double result = expr.Calculate(operands);

        cout << "\nИнфиксная форма: " << expr.GetInfix() << "\n";
        cout << "Постфиксная форма: " << expr.GetPostfix() << "\n";
        cout << "Результат вычисления: " << result << "\n";
    }
    catch (const exception& e)
    {
        cerr << e.what() << "\n";
    }

    return 0;
}