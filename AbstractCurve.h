/**
 * @file AbstractCurve.h
 * @brief Abstract base class for curve interpolation methods
 * 
 * Defines the interface for all curve interpolation classes.
 */

#ifndef ABSTRACTCURVE_H
#define ABSTRACTCURVE_H

namespace qc
{
    class AbstractCurve
    {
    public:
        virtual double f(double x) const = 0;
        virtual ~AbstractCurve() = default;
    };
}

#endif // ABSTRACTCURVE_H
