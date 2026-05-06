/**
 * @file DateCurveVector.cpp
 * @brief Implementation using single vector of objects
 */

#include "DateCurveVector.h"
#include <algorithm>
#include <stdexcept>

namespace qc
{
    DateCurveVector::DateCurveVector(const std::vector<std::chrono::sys_days>& dates,
                                     const std::vector<double>& rates)
    {
        for (size_t i = 0; i < dates.size(); ++i)
        {
            data.emplace_back(dates[i], rates[i]);
        }
    }

    size_t DateCurveVector::FindIndexLinear(const std::chrono::sys_days& date) const
    {
        for (size_t i = 0; i < data.size() - 1; ++i)
        {
            if (date >= data[i].date && date <= data[i + 1].date)
            {
                return i;
            }
        }
        return data.size() - 1;
    }

    size_t DateCurveVector::FindIndexBinary(const std::chrono::sys_days& date) const
    {
        DataPoint searchPoint(date, 0.0);
        auto it = std::lower_bound(data.begin(), data.end(), searchPoint);

        if (it == data.end())
        {
            return data.size() - 1;
        }

        if (it == data.begin())
        {
            return 0;
        }

        size_t index = std::distance(data.begin(), it);

        if (it->date == date)
        {
            return index;
        }

        return index - 1;
    }

    double LinearDateVector::Interpolate(const std::chrono::sys_days& date) const
    {
        if (data.empty())
        {
            throw std::runtime_error("Empty data vector");
        }

        if (date < data.front().date || date > data.back().date)
        {
            throw std::out_of_range("Date is out of range");
        }

        size_t i = FindIndexBinary(date);

        if (i == data.size() - 1)
        {
            return data.back().rate;
        }

        auto date0 = data[i].date;
        auto date1 = data[i + 1].date;
        double rate0 = data[i].rate;
        double rate1 = data[i + 1].rate;

        auto totalDays = (date1 - date0).count();
        auto deltaDays = (date - date0).count();

        if (totalDays == 0)
        {
            return rate0;
        }

        return rate0 + (rate1 - rate0) * deltaDays / totalDays;
    }
}
