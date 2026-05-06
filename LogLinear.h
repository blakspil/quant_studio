/**
 * @file LogLinear.h
 * @brief Log-linear interpolation implementation
 * 
 * Implements log-linear interpolation where the logarithm of values
 * is interpolated linearly. Requires all y-values to be positive.
 */

#ifndef LOGLINEAR_H
#define LOGLINEAR_H

#include "PiecewiseConstant.h"

namespace qc
{
    class LogLinear : public PiecewiseConstant
    {
    public:
        LogLinear(const std::vector<double>& x, const std::vector<double>& y);
        double f(double x) const override;
    };
}

#endif // LOGLINEAR_H
