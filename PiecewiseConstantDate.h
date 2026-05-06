/**
 * @file PiecewiseConstantDate.h
 * @brief Piecewise constant interpolation for dates
 */

#ifndef PIECEWISECONSTANTDATE_H
#define PIECEWISECONSTANTDATE_H

#include "DateCurve.h"

namespace qc
{
    class PiecewiseConstantDate : public DateCurve
    {
    public:
        PiecewiseConstantDate(const std::vector<std::chrono::sys_days>& d,
                              const std::vector<double>& r,
                              SearchMethod method = SearchMethod::Linear);

        double Interpolate(const std::chrono::sys_days& date) const override;
    };
}

#endif // PIECEWISECONSTANTDATE_H
