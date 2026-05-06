/**
 * @file PiecewiseConstantDate.cpp
 * @brief Implementation of piecewise constant date interpolation
 */

#include "PiecewiseConstantDate.h"

namespace qc
{
    PiecewiseConstantDate::PiecewiseConstantDate(const std::vector<std::chrono::sys_days>& d,
                                                 const std::vector<double>& r,
                                                 SearchMethod method)
        : DateCurve(d, r, method)
    {
    }

    double PiecewiseConstantDate::Interpolate(const std::chrono::sys_days& date) const
    {
        if (date < dates.front() || date > dates.back())
        {
            throw std::out_of_range("Date is out of range");
        }

        size_t i = (searchMethod == SearchMethod::Binary) 
                   ? FindIndexBinary(date) 
                   : FindIndexLinear(date);

        if (i == dates.size() - 1)
        {
            return rates.back();
        }

        return rates[i];
    }
}
