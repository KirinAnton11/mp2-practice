// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
// Тестирование верхнетреугольных матриц и динамических векторов

#include <iostream>
#include <locale>
#include <stdexcept>
#include "tmatrix.h"
//---------------------------------------------------------------------------

int main()
{
    setlocale(LC_ALL, "Russian");

    try
    {
        cout << "Тестирование класса TDynamicVector" << endl;
        TDynamicVector<int> vecA(4), vecB(4);
        for (size_t i = 0; i < 4; i++)
        {
            vecA[i] = static_cast<int>(i + 1);
            vecB[i] = static_cast<int>((i + 1) * 2);
        }

        cout << "Вектор A: " << vecA << endl;
        cout << "Вектор B: " << vecB << endl;
        cout << "A + B = " << (vecA + vecB) << endl;
        cout << "A - B = " << (vecA - vecB) << endl;
        cout << "A * 3 = " << (vecA * 3) << endl;
        cout << "Скалярное произведение (A * B) = " << (vecA * vecB) << endl << endl;

        cout << "Тестирование класса TDynamicMatrix (верхнетреугольные матрицы)" << endl;
        const size_t n = 4;
        TDynamicMatrix<int> a(n), b(n), c(n);

        for (size_t i = 0; i < n; i++)
        {
            for (size_t j = i; j < n; j++)
            {
                a[i][j - i] = static_cast<int>(i * 10 + j + 1);
                b[i][j - i] = static_cast<int>((i + 1) * 100 + j);
            }
        }

        cout << "Матрица A:" << endl << a << endl;
        cout << "Матрица B:" << endl << b << endl;

        c = a + b;
        cout << "Матрица C = A + B:" << endl << c << endl;

        cout << "Матрица B - A:" << endl << (b - a) << endl;
        cout << "Матрица A * 2:" << endl << (a * 2) << endl;
        cout << "Умножение матрицы A на вектор vecA:" << endl << (a * vecA) << endl << endl;
        cout << "Произведение матриц A * B:" << endl << (a * b) << endl;

        // Проверка работы исключений при выходе за границы
        cout << "Проверка контроля границ (at):" << endl;
        cout << a.at(10) << endl;
    }
    catch (const std::exception& ex)
    {
        cerr << "Перехвачено исключение: " << ex.what() << endl;
    }

    return 0;
}
//---------------------------------------------------------------------------