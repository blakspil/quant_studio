/**
 * @file Linear.h
 * @brief Linear interpolation implementation
 * 
 * Implements piecewise linear interpolation where values are
 * interpolated linearly between data points.
 */

#ifndef LINEAR_H
#define LINEAR_H

#include "PiecewiseConstant.h"

namespace qc
{
    class Linear : public PiecewiseConstant
    {
    public:
        Linear(const std::vector<double>& x, const std::vector<double>& y);
        double f(double x) const override;
    };
}

#endif // LINEAR_H
