/**
 * @file DateCurveVector.h
 * @brief Date curve using single vector of DataPoint objects
 */

#ifndef DATECURVEVECTOR_H
#define DATECURVEVECTOR_H

#include "DataPoint.h"
#include <vector>

namespace qc
{
    class DateCurveVector
    {
    protected:
        std::vector<DataPoint> data;

        size_t FindIndexLinear(const std::chrono::sys_days& date) const;
        size_t FindIndexBinary(const std::chrono::sys_days& date) const;

    public:
        DateCurveVector(const std::vector<std::chrono::sys_days>& dates,
                        const std::vector<double>& rates);

        virtual double Interpolate(const std::chrono::sys_days& date) const = 0;
        virtual ~DateCurveVector() = default;
    };

    class LinearDateVector : public DateCurveVector
    {
    public:
        using DateCurveVector::DateCurveVector;
        double Interpolate(const std::chrono::sys_days& date) const override;
    };
}

#endif // DATECURVEVECTOR_H
