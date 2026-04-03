#include "Matrix.h"
#include <cstdlib>
#include <ctime>
#include <iomanip>

void Matrix::allocateMemory() {
    data = new int*[rows];
    for (int i = 0; i < rows; ++i) {
        data[i] = new int[cols]();
    }
}

void Matrix::freeMemory() {
    if (data) {
        for (int i = 0; i < rows; ++i) {
            delete[] data[i];
        }
        delete[] data;
        data = nullptr;
    }
}

void Matrix::copyData(const Matrix& other) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            data[i][j] = other.data[i][j];
        }
    }
}

// Конструктор по умолчанию: нулевая матрица 2x2
Matrix::Matrix() : rows(2), cols(2) {
    allocateMemory();
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            data[i][j] = 0;
}

// Конструктор с размерами: случайные значения
Matrix::Matrix(int r, int c) : rows(r), cols(c) {
    static bool seeded = false;
    if (!seeded) {
        std::srand(std::time(nullptr));
        seeded = true;
    }
    allocateMemory();
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            data[i][j] = std::rand() % 100;
}

// Конструктор копирования
Matrix::Matrix(const Matrix& other) : rows(other.rows), cols(other.cols) {
    allocateMemory();
    copyData(other);
}

// Деструктор
Matrix::~Matrix() {
    freeMemory();
}

// Оператор присваивания
Matrix& Matrix::operator=(const Matrix& other) {
    if (this == &other) return *this;
    freeMemory();
    rows = other.rows;
    cols = other.cols;
    allocateMemory();
    copyData(other);
    return *this;
}

// Сложение
Matrix Matrix::operator+(const Matrix& other) const {
    if (rows != other.rows || cols != other.cols) {
        throw std::invalid_argument("Matrix dimensions must match for addition");
    }
    Matrix result(rows, cols);
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            result.data[i][j] = data[i][j] + other.data[i][j];
    return result;
}

// Вычитание
Matrix Matrix::operator-(const Matrix& other) const {
    if (rows != other.rows || cols != other.cols) {
        throw std::invalid_argument("Matrix dimensions must match for subtraction");
    }
    Matrix result(rows, cols);
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            result.data[i][j] = data[i][j] - other.data[i][j];
    return result;
}

// Умножение на число
Matrix Matrix::operator*(int scalar) const {
    Matrix result(rows, cols);
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            result.data[i][j] = data[i][j] * scalar;
    return result;
}

// Умножение матриц
Matrix Matrix::operator*(const Matrix& other) const {
    if (cols != other.rows) {
        throw std::invalid_argument("Invalid dimensions for matrix multiplication");
    }
    Matrix result(rows, other.cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < other.cols; ++j) {
            result.data[i][j] = 0;
            for (int k = 0; k < cols; ++k) {
                result.data[i][j] += data[i][k] * other.data[k][j];
            }
        }
    }
    return result;
}

// Сравнение
bool Matrix::operator==(const Matrix& other) const {
    if (rows != other.rows || cols != other.cols) return false;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            if (data[i][j] != other.data[i][j]) return false;
    return true;
}

// Ввод
std::istream& operator>>(std::istream& is, Matrix& mat) {
    for (int i = 0; i < mat.rows; ++i)
        for (int j = 0; j < mat.cols; ++j)
            is >> mat.data[i][j];
    return is;
}

// Вывод
std::ostream& operator<<(std::ostream& os, const Matrix& mat) {
    for (int i = 0; i < mat.rows; ++i) {
        for (int j = 0; j < mat.cols; ++j) {
            os << std::setw(5) << mat.data[i][j] << " ";
        }
        os << std::endl;
    }
    return os;
}

// Максимальный элемент
int Matrix::getMax() const {
    if (rows == 0 || cols == 0) return 0;
    int maxVal = data[0][0];
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            if (data[i][j] > maxVal)
                maxVal = data[i][j];
    return maxVal;
}