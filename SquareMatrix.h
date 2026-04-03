#ifndef SQUAREMATRIX_H
#define SQUAREMATRIX_H

#include "Matrix.h"

class SquareMatrix : public Matrix {
public:
    // Конструктор по умолчанию (2x2)
    SquareMatrix();

    // Конструктор с размером n x n
    explicit SquareMatrix(int n);
    
    // Конструктор копирования SquareMatrix
    SquareMatrix(const SquareMatrix& other);

    // Конструктор из Matrix (проверяет квадратность)
    explicit SquareMatrix(const Matrix& other);

    // Оператор присваивания
    SquareMatrix& operator=(const SquareMatrix& other);

    // Вычисление определителя
    int determinant() const;

    // Проверка симметричности
    bool isSymmetric() const;

    // Возведение в степень (целая неотрицательная)
    SquareMatrix pow(int exponent) const;
};
#endif