#include "SquareMatrix.h"
#include <stdexcept>

SquareMatrix::SquareMatrix() : Matrix() {}

SquareMatrix::SquareMatrix(int n) : Matrix(n, n) {}

SquareMatrix::SquareMatrix(const SquareMatrix& other) : Matrix(other) {}

SquareMatrix::SquareMatrix(const Matrix& other) : Matrix(other) {
    if (rows != cols) {
        throw std::invalid_argument("Matrix must be square to create SquareMatrix");
    }
}

SquareMatrix& SquareMatrix::operator=(const SquareMatrix& other) {
    if (this == &other) return *this;
    Matrix::operator=(other);
    return *this;
}

// Рекурсивное вычисление определителя (минорами)
int determinantRec(int** mat, int n) {
    if (n == 1) return mat[0][0];
    if (n == 2) return mat[0][0] * mat[1][1] - mat[0][1] * mat[1][0];
    int det = 0;
    int sign = 1;
    int** subMat = new int*[n - 1];
    for (int i = 0; i < n - 1; ++i)
        subMat[i] = new int[n - 1];
    for (int col = 0; col < n; ++col) {
        int subRow = 0;
        for (int i = 1; i < n; ++i) {
            int subCol = 0;
            for (int j = 0; j < n; ++j) {
                if (j == col) continue;
                subMat[subRow][subCol] = mat[i][j];
                subCol++;
            }
            subRow++;
        }
        det += sign * mat[0][col] * determinantRec(subMat, n - 1);
        sign = -sign;
    }
    for (int i = 0; i < n - 1; ++i)
        delete[] subMat[i];
    delete[] subMat;
    return det;
}

int SquareMatrix::determinant() const {
    if (rows != cols) {
        throw std::logic_error("Not a square matrix");
    }
    int** mat = new int*[rows];
    for (int i = 0; i < rows; ++i) {
        mat[i] = new int[cols];
        for (int j = 0; j < cols; ++j)
            mat[i][j] = data[i][j];
    }
    int det = determinantRec(mat, rows);
    for (int i = 0; i < rows; ++i)
        delete[] mat[i];
    delete[] mat;
    return det;
}

bool SquareMatrix::isSymmetric() const {
    if (rows != cols) return false;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            if (data[i][j] != data[j][i])
                return false;
    return true;
}

SquareMatrix SquareMatrix::pow(int exponent) const {
    if (exponent < 0) {
        throw std::invalid_argument("Exponent must be non-negative");
    }
    if (rows != cols) {
        throw std::logic_error("Power defined only for square matrices");
    }

    SquareMatrix result(rows);
    // Единичная матрица
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            result.data[i][j] = (i == j) ? 1 : 0;

    if (exponent == 0) return result;

    SquareMatrix base = *this;
    for (int exp = exponent; exp > 0; exp >>= 1) {
        if (exp & 1) {
            Matrix temp = result * base;
            result = SquareMatrix(temp);  // Теперь работает, т.к. конструктор explicit
        }
        Matrix temp = base * base;
        base = SquareMatrix(temp);
    }
    return result;
}