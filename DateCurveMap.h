/**
 * @file DateCurveMap.h
 * @brief Date curve using std::map data structure
 */

#ifndef DATECURVEMAP_H
#define DATECURVEMAP_H

#include <map>
#include <vector>
#include <chrono>

namespace qc
{
    class DateCurveMap
    {
    protected:
        std::map<std::chrono::sys_days, double> dataMap;

    public:
        DateCurveMap(const std::vector<std::chrono::sys_days>& dates,
                     const std::vector<double>& rates);

        virtual double Interpolate(const std::chrono::sys_days& date) const = 0;
        virtual ~DateCurveMap() = default;
    };

    class LinearDateMap : public DateCurveMap
    {
    public:
        using DateCurveMap::DateCurveMap;
        double Interpolate(const std::chrono::sys_days& date) const override;
    };
}

#endif // DATECURVEMAP_H
