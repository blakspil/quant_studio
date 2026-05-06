/**
 * @file PerformanceTest.cpp
 * @brief Implementation of performance testing
 */

#include "PerformanceTest.h"
#include "CSVReader.h"
#include "DateCurve.h"
#include "DateCurveMap.h"
#include "DateCurveVector.h"
#include "PiecewiseConstantDate.h"
#include "LinearDate.h"
#include <iostream>
#include <iomanip>
#include <random>

namespace qc
{
    template<typename CurveType>
    TimingResult PerformanceTest::TestInterpolation(
        const std::string& inputFile,
        const std::string& outputFile,
        CurveType* curve,
        const std::string& description)
    {
        TimingResult result;
        result.description = description;

        // Measure loading time
        auto startLoad = std::chrono::high_resolution_clock::now();

        std::vector<std::chrono::sys_days> inputDates;
        std::vector<double> inputRates;

        if (!ReadCSV(inputFile, inputDates, inputRates))
        {
            throw std::runtime_error("Failed to read input file");
        }

        auto endLoad = std::chrono::high_resolution_clock::now();
        result.loadTimeMs = std::chrono::duration<double, std::milli>(endLoad - startLoad).count();

        // Measure interpolation time
        auto startInterpolate = std::chrono::high_resolution_clock::now();

        std::vector<std::chrono::sys_days> outputDates;
        std::vector<double> outputRates;

        auto startDate = inputDates.front();
        auto endDate = inputDates.back();

        for (auto date = startDate; date <= endDate; date += std::chrono::days{1})
        {
            try
            {
                double rate = curve->Interpolate(date);
                outputDates.push_back(date);
                outputRates.push_back(rate);
            }
            catch (const std::exception& e)
            {
                // Skip dates out of range
            }
        }

        auto endInterpolate = std::chrono::high_resolution_clock::now();
        result.interpolateTimeMs = std::chrono::duration<double, std::milli>(endInterpolate - startInterpolate).count();

        // Measure writing time
        auto startWrite = std::chrono::high_resolution_clock::now();

        if (!WriteCSV(outputFile, outputDates, outputRates))
        {
            throw std::runtime_error("Failed to write output file");
        }

        auto endWrite = std::chrono::high_resolution_clock::now();
        result.writeTimeMs = std::chrono::duration<double, std::milli>(endWrite - startWrite).count();

        result.totalTimeMs = result.loadTimeMs + result.interpolateTimeMs + result.writeTimeMs;

        return result;
    }

    // Explicit template instantiations
    template TimingResult PerformanceTest::TestInterpolation<DateCurve>(
        const std::string&, const std::string&, DateCurve*, const std::string&);
    template TimingResult PerformanceTest::TestInterpolation<PiecewiseConstantDate>(
        const std::string&, const std::string&, PiecewiseConstantDate*, const std::string&);
    template TimingResult PerformanceTest::TestInterpolation<LinearDate>(
        const std::string&, const std::string&, LinearDate*, const std::string&);
    template TimingResult PerformanceTest::TestInterpolation<LinearDateMap>(
        const std::string&, const std::string&, LinearDateMap*, const std::string&);
    template TimingResult PerformanceTest::TestInterpolation<LinearDateVector>(
        const std::string&, const std::string&, LinearDateVector*, const std::string&);

    void PerformanceTest::PrintResults(const std::vector<TimingResult>& results)
    {
        std::cout << "\n" << std::string(100, '=') << "\n";
        std::cout << "PERFORMANCE TEST RESULTS\n";
        std::cout << std::string(100, '=') << "\n\n";

        std::cout << std::left << std::setw(50) << "Configuration"
                  << std::right << std::setw(12) << "Load (ms)"
                  << std::setw(12) << "Interp (ms)"
                  << std::setw(12) << "Write (ms)"
                  << std::setw(12) << "Total (ms)" << "\n";
        std::cout << std::string(100, '-') << "\n";

        for (const auto& result : results)
        {
            std::cout << std::left << std::setw(50) << result.description
                      << std::right << std::fixed << std::setprecision(2)
                      << std::setw(12) << result.loadTimeMs
                      << std::setw(12) << result.interpolateTimeMs
                      << std::setw(12) << result.writeTimeMs
                      << std::setw(12) << result.totalTimeMs << "\n";
        }

        std::cout << std::string(100, '=') << "\n";

        // Find fastest configuration
        if (!results.empty())
        {
            auto fastest = std::min_element(results.begin(), results.end(),
                [](const TimingResult& a, const TimingResult& b) {
                    return a.totalTimeMs < b.totalTimeMs;
                });

            std::cout << "\nFastest configuration: " << fastest->description
                      << " (" << fastest->totalTimeMs << " ms)\n";
        }
    }

    void PerformanceTest::GenerateTestData(
        const std::string& filename,
        int numPoints,
        int dayInterval)
    {
        std::vector<std::chrono::sys_days> dates;
        std::vector<double> rates;

        auto startDate = std::chrono::year_month_day{
            std::chrono::year{2020},
            std::chrono::month{1},
            std::chrono::day{1}
        };

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<> dis(0.01, 0.05);

        double currentRate = 0.025;

        for (int i = 0; i < numPoints; ++i)
        {
            auto date = std::chrono::sys_days{startDate} + std::chrono::days{i * dayInterval};

            currentRate += dis(gen) * 0.001 - 0.0005;
            currentRate = std::max(0.001, std::min(0.1, currentRate));

            dates.push_back(date);
            rates.push_back(currentRate);
        }

        if (!WriteCSV(filename, dates, rates))
        {
            throw std::runtime_error("Failed to generate test data");
        }

        std::cout << "Generated " << numPoints << " test data points in " << filename << "\n";
    }
}
