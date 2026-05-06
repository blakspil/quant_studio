/**
 * @file PiecewiseConstant.cpp
 * @brief Implementation of PiecewiseConstant class
 */

#include "PiecewiseConstant.h"

namespace qc
{
    PiecewiseConstant::PiecewiseConstant(const std::vector<double>& x, const std::vector<double>& y)
        : xValues(x), yValues(y)
    {
        if (x.size() != y.size() || x.empty())
        {
            throw std::invalid_argument("Vectors must have the same non-zero size");
        }
    }

    size_t PiecewiseConstant::FindIndex(double x) const
    {
        for (size_t i = 0; i < xValues.size() - 1; ++i)
        {
            if (x >= xValues[i] && x <= xValues[i + 1])
            {
                return i;
            }
        }
        return xValues.size() - 1;
    }

    double PiecewiseConstant::f(double x) const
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

        return yValues[i];
    }
}
