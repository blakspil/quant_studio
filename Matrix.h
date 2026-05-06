/**
 * @file Matrix.h
 * @brief Matrix class with +, * and << operators
 */

#ifndef MATRIX_H
#define MATRIX_H

#include <vector>
#include <iostream>
#include <stdexcept>
#include <iomanip>

namespace qc
{
    class Matrix
    {
    private:
        size_t rows;
        size_t cols;
        std::vector<std::vector<double>> data;

    public:
        // Construct a zero matrix of given size
        Matrix(size_t rows, size_t cols);

        // Construct from a 2-D initialiser list  e.g. Matrix A({{1,2},{3,4}})
        Matrix(std::initializer_list<std::initializer_list<double>> values);

        // Default-constructed empty matrix  (needed for C = A * B)
        Matrix() : rows(0), cols(0) {}

        // Element access
        double& operator()(size_t r, size_t c);
        const double& operator()(size_t r, size_t c) const;

        size_t Rows() const { return rows; }
        size_t Cols() const { return cols; }

        // Matrix addition
        Matrix operator+(const Matrix& other) const;

        // Matrix subtraction
        Matrix operator-(const Matrix& other) const;

        // Matrix multiplication
        Matrix operator*(const Matrix& other) const;

        // Transpose
        Matrix Transpose() const;

        // Determinant (square matrices only)
        double Determinant() const;

        // Inverse (square matrices only, throws if singular)
        Matrix Inverse() const;

        // Print to stream
        friend std::ostream& operator<<(std::ostream& os, const Matrix& m);
    };

} // namespace qc

#endif // MATRIX_H
