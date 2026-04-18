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
    SquareMatrix& operator=(const SquareMatrix& other);
    int determinant() const;
    bool isSymmetric() const;
    // Возведение в степень (целая неотрицательная)
    SquareMatrix pow(int exponent) const;
};
#endif