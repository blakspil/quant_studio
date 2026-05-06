/**
 * @file PiecewiseConstant.h
 * @brief Piecewise constant interpolation implementation
 * 
 * Implements step-wise constant interpolation where the function
 * value remains constant within each interval.
 */

#ifndef PIECEWISECONSTANT_H
#define PIECEWISECONSTANT_H

#include "AbstractCurve.h"
#include <vector>
#include <stdexcept>

namespace qc
{
    class PiecewiseConstant : public AbstractCurve
    {
    protected:
        std::vector<double> xValues;
        std::vector<double> yValues;

        size_t FindIndex(double x) const;

    public:
        PiecewiseConstant(const std::vector<double>& x, const std::vector<double>& y);
        double f(double x) const override;
        virtual ~PiecewiseConstant() = default;
    };
}

#endif // PIECEWISECONSTANT_H
