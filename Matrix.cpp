/**
 * @file Matrix.cpp
 * @brief Implementation of the Matrix class
 */

#include "Matrix.h"
#include <cmath>

namespace qc
{
    Matrix::Matrix(size_t rows, size_t cols)
        : rows(rows), cols(cols), data(rows, std::vector<double>(cols, 0.0))
    {
    }

    Matrix::Matrix(std::initializer_list<std::initializer_list<double>> values)
    {
        rows = values.size();
        cols = (rows > 0) ? values.begin()->size() : 0;
        data.reserve(rows);

        for (const auto& row : values)
        {
            if (row.size() != cols)
                throw std::invalid_argument("All rows must have the same number of columns");
            data.emplace_back(row);
        }
    }

    double& Matrix::operator()(size_t r, size_t c)
    {
        if (r >= rows || c >= cols)
            throw std::out_of_range("Matrix index out of range");
        return data[r][c];
    }

    const double& Matrix::operator()(size_t r, size_t c) const
    {
        if (r >= rows || c >= cols)
            throw std::out_of_range("Matrix index out of range");
        return data[r][c];
    }

    Matrix Matrix::operator+(const Matrix& other) const
    {
        if (rows != other.rows || cols != other.cols)
            throw std::invalid_argument("Matrix dimensions must match for addition");

        Matrix result(rows, cols);
        for (size_t r = 0; r < rows; ++r)
            for (size_t c = 0; c < cols; ++c)
                result(r, c) = data[r][c] + other(r, c);

        return result;
    }

    Matrix Matrix::operator*(const Matrix& other) const
    {
        if (cols != other.rows)
            throw std::invalid_argument(
                "Matrix dimensions incompatible for multiplication: "
                "left cols must equal right rows");

        Matrix result(rows, other.cols);
        for (size_t r = 0; r < rows; ++r)
            for (size_t c = 0; c < other.cols; ++c)
                for (size_t k = 0; k < cols; ++k)
                    result(r, c) += data[r][k] * other(k, c);

        return result;
    }

    Matrix Matrix::operator-(const Matrix& other) const
    {
        if (rows != other.rows || cols != other.cols)
            throw std::invalid_argument("Matrix dimensions must match for subtraction");

        Matrix result(rows, cols);
        for (size_t r = 0; r < rows; ++r)
            for (size_t c = 0; c < cols; ++c)
                result(r, c) = data[r][c] - other(r, c);

        return result;
    }

    Matrix Matrix::Transpose() const
    {
        Matrix result(cols, rows);
        for (size_t r = 0; r < rows; ++r)
            for (size_t c = 0; c < cols; ++c)
                result(c, r) = data[r][c];
        return result;
    }

    // Recursive cofactor expansion for determinant
    double Matrix::Determinant() const
    {
        if (rows != cols)
            throw std::invalid_argument("Determinant requires a square matrix");

        size_t n = rows;

        if (n == 1) return data[0][0];
        if (n == 2) return data[0][0] * data[1][1] - data[0][1] * data[1][0];

        double det = 0.0;
        for (size_t c = 0; c < n; ++c)
        {
            // Build sub-matrix excluding row 0 and column c
            Matrix sub(n - 1, n - 1);
            for (size_t r = 1; r < n; ++r)
            {
                size_t sc = 0;
                for (size_t k = 0; k < n; ++k)
                {
                    if (k == c) continue;
                    sub(r - 1, sc++) = data[r][k];
                }
            }
            double sign = (c % 2 == 0) ? 1.0 : -1.0;
            det += sign * data[0][c] * sub.Determinant();
        }
        return det;
    }

    // Gauss-Jordan elimination to compute inverse
    Matrix Matrix::Inverse() const
    {
        if (rows != cols)
            throw std::invalid_argument("Inverse requires a square matrix");

        size_t n = rows;
        double det = Determinant();
        if (std::abs(det) < 1e-12)
            throw std::runtime_error("Matrix is singular (determinant = 0), cannot invert");

        // Augment [A | I]
        std::vector<std::vector<double>> aug(n, std::vector<double>(2 * n, 0.0));
        for (size_t r = 0; r < n; ++r)
        {
            for (size_t c = 0; c < n; ++c)
                aug[r][c] = data[r][c];
            aug[r][n + r] = 1.0;
        }

        // Forward elimination
        for (size_t col = 0; col < n; ++col)
        {
            // Pivot: find row with largest absolute value
            size_t pivot = col;
            for (size_t r = col + 1; r < n; ++r)
                if (std::abs(aug[r][col]) > std::abs(aug[pivot][col]))
                    pivot = r;
            std::swap(aug[col], aug[pivot]);

            double pivotVal = aug[col][col];
            for (size_t k = 0; k < 2 * n; ++k)
                aug[col][k] /= pivotVal;

            for (size_t r = 0; r < n; ++r)
            {
                if (r == col) continue;
                double factor = aug[r][col];
                for (size_t k = 0; k < 2 * n; ++k)
                    aug[r][k] -= factor * aug[col][k];
            }
        }

        Matrix result(n, n);
        for (size_t r = 0; r < n; ++r)
            for (size_t c = 0; c < n; ++c)
                result(r, c) = aug[r][n + c];

        return result;
    }

    std::ostream& operator<<(std::ostream& os, const Matrix& m)
    {
        os << "\n";
        for (size_t r = 0; r < m.rows; ++r)
        {
            os << "  [ ";
            for (size_t c = 0; c < m.cols; ++c)
            {
                os << std::setw(8) << std::fixed << std::setprecision(2) << m(r, c);
                if (c + 1 < m.cols) os << "  ";
            }
            os << " ]\n";
        }
        return os;
    }

} // namespace qc
