/**
 * @file DateCurveMap.cpp
 * @brief Implementation using std::map
 */

#include "DateCurveMap.h"
#include <stdexcept>

namespace qc
{
    DateCurveMap::DateCurveMap(const std::vector<std::chrono::sys_days>& dates,
                               const std::vector<double>& rates)
    {
        for (size_t i = 0; i < dates.size(); ++i)
        {
            dataMap[dates[i]] = rates[i];
        }
    }

    double LinearDateMap::Interpolate(const std::chrono::sys_days& date) const
    {
        if (dataMap.empty())
        {
            throw std::runtime_error("Empty data map");
        }

        auto it = dataMap.lower_bound(date);

        // Exact match
        if (it != dataMap.end() && it->first == date)
        {
            return it->second;
        }

        // Before first date
        if (it == dataMap.begin())
        {
            throw std::out_of_range("Date is before range");
        }

        // After last date
        if (it == dataMap.end())
        {
            return dataMap.rbegin()->second;
        }

        // Interpolate between two points
        auto it1 = it;
        auto it0 = std::prev(it);

        auto date0 = it0->first;
        auto date1 = it1->first;
        double rate0 = it0->second;
        double rate1 = it1->second;

        auto totalDays = (date1 - date0).count();
        auto deltaDays = (date - date0).count();

        if (totalDays == 0)
        {
            return rate0;
        }

        return rate0 + (rate1 - rate0) * deltaDays / totalDays;
    }
}
