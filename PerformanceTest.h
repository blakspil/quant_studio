/**
 * @file PerformanceTest.h
 * @brief Performance testing framework
 */

#ifndef PERFORMANCETEST_H
#define PERFORMANCETEST_H

#include <chrono>
#include <string>
#include <vector>
#include <functional>

namespace qc
{
    struct TimingResult
    {
        std::string description;
        double loadTimeMs;
        double interpolateTimeMs;
        double writeTimeMs;
        double totalTimeMs;
    };

    class PerformanceTest
    {
    public:
        template<typename CurveType>
        static TimingResult TestInterpolation(
            const std::string& inputFile,
            const std::string& outputFile,
            CurveType* curve,
            const std::string& description);

        static void PrintResults(const std::vector<TimingResult>& results);

        static void GenerateTestData(
            const std::string& filename,
            int numPoints,
            int dayInterval = 30);
    };
}

#endif // PERFORMANCETEST_H
