/**
 * @file LinearDate.cpp
 * @brief Implementation of linear date interpolation
 */

#include "LinearDate.h"

namespace qc
{
    LinearDate::LinearDate(const std::vector<std::chrono::sys_days>& d,
                           const std::vector<double>& r,
                           SearchMethod method)
        : DateCurve(d, r, method)
    {
    }

    double LinearDate::Interpolate(const std::chrono::sys_days& date) const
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

        auto date0 = dates[i];
        auto date1 = dates[i + 1];
        double rate0 = rates[i];
        double rate1 = rates[i + 1];

        auto totalDays = (date1 - date0).count();
        auto deltaDays = (date - date0).count();

        if (totalDays == 0)
        {
            return rate0;
        }

        return rate0 + (rate1 - rate0) * deltaDays / totalDays;
    }
}
