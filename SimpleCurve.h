#ifndef SIMPLECURVE_H
#define SIMPLECURVE_H

#include <vector>
#include <stdexcept>

namespace qc
{
    class SimpleCurve
    {
    private:
        std::vector<double> xValues;
        std::vector<double> yValues;

    public:
        SimpleCurve(const std::vector<double>& x, const std::vector<double>& y)
            : xValues(x), yValues(y)
        {
            if (x.size() != y.size() || x.empty())
            {
                throw std::invalid_argument("Vectors must have the same non-zero size");
            }
        }

        double f(double x) const
        {
            if (x < xValues.front() || x > xValues.back())
            {
                throw std::out_of_range("x is out of range");
            }

            // Find the interval containing x
            for (size_t i = 0; i < xValues.size() - 1; ++i)
            {
                if (x >= xValues[i] && x <= xValues[i + 1])
                {
                    // Linear interpolation
                    double x0 = xValues[i];
                    double x1 = xValues[i + 1];
                    double y0 = yValues[i];
                    double y1 = yValues[i + 1];

                    return y0 + (y1 - y0) * (x - x0) / (x1 - x0);
                }
            }

            return yValues.back();
        }

        double fPolynomial(double x) const
        {
            if (x < xValues.front() || x > xValues.back())
            {
                throw std::out_of_range("x is out of range");
            }

            // Lagrange polynomial interpolation
            double result = 0.0;
            size_t n = xValues.size();

            for (size_t i = 0; i < n; ++i)
            {
                double term = yValues[i];
                for (size_t j = 0; j < n; ++j)
                {
                    if (i != j)
                    {
                        term *= (x - xValues[j]) / (xValues[i] - xValues[j]);
                    }
                }
                result += term;
            }

            return result;
        }
    };
}

#endif // SIMPLECURVE_H
