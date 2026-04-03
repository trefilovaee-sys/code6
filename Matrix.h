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

    // Перегрузка оператора присваивания
    Matrix& operator=(const Matrix& other);

    // Сложение матриц
    Matrix operator+(const Matrix& other) const;

    // Вычитание матриц
    Matrix operator-(const Matrix& other) const;

    // Умножение матрицы на число
    Matrix operator*(int scalar) const;

    // Умножение матриц
    Matrix operator*(const Matrix& other) const;

    // Сравнение на равенство
    bool operator==(const Matrix& other) const;

    // Ввод из потока
    friend std::istream& operator>>(std::istream& is, Matrix& mat);

    // Вывод в поток
    friend std::ostream& operator<<(std::ostream& os, const Matrix& mat);

    // Метод для получения максимального элемента
    int getMax() const;

    // Геттеры
    int getRows() const { return rows; }
    int getCols() const { return cols; }
};
#endif