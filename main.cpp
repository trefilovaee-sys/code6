#include <iostream>
#include "Matrix.h"
#include "SquareMatrix.h"

int main() {
    std::cout << "Класс Matrix" << std::endl;
    // Конструктор по умолчанию
    Matrix m1;
    std::cout << "Матрица m1 (2x2 нулевая):\n" << m1 << std::endl;
    // Конструктор с размерами (случайные)
    Matrix m2(3, 3);
    std::cout << "Матрица m2 (3x3 случайная):\n" << m2 << std::endl;
    Matrix m3(3, 3);
    std::cout << "Матрица m3 (3x3 случайная):\n" << m3 << std::endl;
    // Операторы + - *
    Matrix sum = m2 + m3;
    std::cout << "m2 + m3:\n" << sum << std::endl;
    Matrix diff = m2 - m3;
    std::cout << "m2 - m3:\n" << diff << std::endl;
    Matrix scaled = m2 * 2;
    std::cout << "m2 * 2:\n" << scaled << std::endl;
    // Умножение матриц
    Matrix m4(3, 2);
    Matrix m5(2, 4);
    Matrix prod = m4 * m5;
    std::cout << "Умножение 3x2 * 2x4:\n" << prod << std::endl;
    // Оператор ==
    std::cout << "m2 == m3? " << (m2 == m3 ? "true" : "false") << std::endl;
    // Максимальный элемент
    std::cout << "Максимум в m2: " << m2.getMax() << std::endl;
    // Ввод с клавиатуры
    Matrix m6(2, 2);
    std::cout << "Введите 4 целых числа для матрицы 2x2:\n";
    std::cin >> m6;
    std::cout << "Вы ввели:\n" << m6 << std::endl;

    std::cout << "\nКласс SquareMatrix" << std::endl;
    SquareMatrix sq1(3);
    std::cout << "Квадратная матрица sq1:\n" << sq1 << std::endl;
    std::cout << "Определитель sq1: " << sq1.determinant() << std::endl;
    std::cout << "Симметрична? " << (sq1.isSymmetric() ? "да" : "нет") << std::endl;
    SquareMatrix sq2(2);
    std::cout << "\nКвадратная матрица sq2:\n" << sq2 << std::endl;
    SquareMatrix sq2_pow2 = sq2.pow(2);
    std::cout << "sq2 в степени 2:\n" << sq2_pow2 << std::endl;
    SquareMatrix sq2_pow3 = sq2.pow(3);
    std::cout << "sq2 в степени 3:\n" << sq2_pow3 << std::endl;
    SquareMatrix identity = sq2.pow(0);
    std::cout << "sq2 в степени 0 (единичная):\n" << identity << std::endl;
    std::cout << "\nСоздание SquareMatrix из квадратной Matrix" << std::endl;
    Matrix squareMat(2, 2);  // Создаём квадратную матрицу 2x2
    std::cout << "Обычная матрица 2x2:\n" << squareMat << std::endl;
    SquareMatrix sqFromMat(squareMat);  // Явное преобразование
    std::cout << "Преобразована в SquareMatrix:\n" << sqFromMat << std::endl;
    std::cout << "Её определитель: " << sqFromMat.determinant() << std::endl;
    return 0;
}