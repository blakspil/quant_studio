/**
 * @file DateCurve.h
 * @brief Base class for date-based curve interpolation
 */

#ifndef DATECURVE_H
#define DATECURVE_H

#include <vector>
#include <chrono>
#include <stdexcept>

namespace qc
{
    enum class SearchMethod
    {
        Linear,
        Binary
    };

    class DateCurve
    {
    protected:
        std::vector<std::chrono::sys_days> dates;
        std::vector<double> rates;
        SearchMethod searchMethod;

        size_t FindIndexLinear(const std::chrono::sys_days& date) const;
        size_t FindIndexBinary(const std::chrono::sys_days& date) const;

    public:
        DateCurve(const std::vector<std::chrono::sys_days>& d,
                  const std::vector<double>& r,
                  SearchMethod method = SearchMethod::Linear);

        virtual double Interpolate(const std::chrono::sys_days& date) const = 0;
        virtual ~DateCurve() = default;

        void SetSearchMethod(SearchMethod method) { searchMethod = method; }
        SearchMethod GetSearchMethod() const { return searchMethod; }
    };
}

#endif // DATECURVE_H
