/**
 * @file DataPoint.h
 * @brief Data point structure for date-rate pairs
 */

#ifndef DATAPOINT_H
#define DATAPOINT_H

#include <chrono>

namespace qc
{
    struct DataPoint
    {
        std::chrono::sys_days date;
        double rate;

        DataPoint() = default;
        DataPoint(std::chrono::sys_days d, double r) : date(d), rate(r) {}

        bool operator<(const DataPoint& other) const
        {
            return date < other.date;
        }
    };
}

#endif // DATAPOINT_H
