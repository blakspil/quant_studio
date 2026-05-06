/**
 * @file Linear.cpp
 * @brief Implementation of Linear class
 */

#include "Linear.h"

namespace qc
{
    Linear::Linear(const std::vector<double>& x, const std::vector<double>& y)
        : PiecewiseConstant(x, y)
    {
    }

    double Linear::f(double x) const
    {
        if (x < xValues.front() || x > xValues.back())
        {
            throw std::out_of_range("x is out of range");
        }

        size_t i = FindIndex(x);

        if (i == xValues.size() - 1)
        {
            return yValues.back();
        }

        double x0 = xValues[i];
        double x1 = xValues[i + 1];
        double y0 = yValues[i];
        double y1 = yValues[i + 1];

        return y0 + (y1 - y0) * (x - x0) / (x1 - x0);
    }
}
