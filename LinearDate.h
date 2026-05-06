/**
 * @file LinearDate.h
 * @brief Linear interpolation for dates
 */

#ifndef LINEARDATE_H
#define LINEARDATE_H

#include "DateCurve.h"

namespace qc
{
    class LinearDate : public DateCurve
    {
    public:
        LinearDate(const std::vector<std::chrono::sys_days>& d,
                   const std::vector<double>& r,
                   SearchMethod method = SearchMethod::Linear);

        double Interpolate(const std::chrono::sys_days& date) const override;
    };
}

#endif // LINEARDATE_H
