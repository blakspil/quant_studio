/**
 * @file LogLinear.cpp
 * @brief Implementation of LogLinear class
 */

#include "LogLinear.h"
#include <cmath>

namespace qc
{
    LogLinear::LogLinear(const std::vector<double>& x, const std::vector<double>& y)
        : PiecewiseConstant(x, y)
    {
        for (const auto& val : y)
        {
            if (val <= 0.0)
            {
                throw std::invalid_argument("All y values must be positive for log-linear interpolation");
            }
        }
    }

    double LogLinear::f(double x) const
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

        double logY0 = std::log(y0);
        double logY1 = std::log(y1);

        double logY = logY0 + (logY1 - logY0) * (x - x0) / (x1 - x0);
        return std::exp(logY);
    }
}
