#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>

class Matrix {
protected:
    int rows;
    int cols;
    int** data;
    void allocateMemory();
    void freeMemory();
    void copyData(const Matrix& other);

public:
    // Конструктор по умолчанию (2x2 нулевая матрица)
    Matrix();
    // Конструктор с размерами (случайные значения от 0 до 99)
    Matrix(int r, int c);
    // Конструктор копирования
    Matrix(const Matrix& other);
    // Деструктор
    ~Matrix();
    Matrix& operator=(const Matrix& other);
    Matrix operator+(const Matrix& other) const;
    Matrix operator-(const Matrix& other) const;
    Matrix operator*(int scalar) const;
    Matrix operator*(const Matrix& other) const;
    bool operator==(const Matrix& other) const;
    friend std::istream& operator>>(std::istream& is, Matrix& mat);
    friend std::ostream& operator<<(std::ostream& os, const Matrix& mat);
    // Метод для получения максимального элемента
    int getMax() const;
    // Геттеры
    int getRows() const { return rows; }
    int getCols() const { return cols; }
};
#endif