/**
 * @file DateCurve.cpp
 * @brief Implementation of DateCurve base class
 */

#include "DateCurve.h"
#include <algorithm>

namespace qc
{
    DateCurve::DateCurve(const std::vector<std::chrono::sys_days>& d,
                         const std::vector<double>& r,
                         SearchMethod method)
        : dates(d), rates(r), searchMethod(method)
    {
        if (dates.size() != rates.size() || dates.empty())
        {
            throw std::invalid_argument("Vectors must have the same non-zero size");
        }
    }

    size_t DateCurve::FindIndexLinear(const std::chrono::sys_days& date) const
    {
        for (size_t i = 0; i < dates.size() - 1; ++i)
        {
            if (date >= dates[i] && date <= dates[i + 1])
            {
                return i;
            }
        }
        return dates.size() - 1;
    }

    size_t DateCurve::FindIndexBinary(const std::chrono::sys_days& date) const
    {
        auto it = std::lower_bound(dates.begin(), dates.end(), date);

        if (it == dates.end())
        {
            return dates.size() - 1;
        }

        if (it == dates.begin())
        {
            return 0;
        }

        size_t index = std::distance(dates.begin(), it);

        if (*it == date)
        {
            return index;
        }

        return index - 1;
    }
}
