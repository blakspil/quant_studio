/**
 * @file main.cpp
 * @brief Performance comparison of curve interpolation methods
 * 
 * Compares performance of different interpolation methods and data structures:
 * - Linear vs Binary search
 * - Piecewise constant vs Linear interpolation
 * - Map vs Multiple vectors vs Single vector of objects
 * - Measures timing of CSV loading, interpolation, and writing
 */

#include <iostream>
#include <vector>
#include "CSVReader.h"
#include "PiecewiseConstantDate.h"
#include "LinearDate.h"
#include "DateCurveMap.h"
#include "DateCurveVector.h"
#include "PerformanceTest.h"

using namespace std;
using namespace qc;

int main()
{
	try
	{
		// Generate test data with 500 points spanning ~41 years (30-day intervals)
		const string inputFile = "input_rates.csv";
		const int numDataPoints = 500;
		const int dayInterval = 30;

		cout << "Generating test data...\n";
		PerformanceTest::GenerateTestData(inputFile, numDataPoints, dayInterval);
		cout << "Test data will cover approximately " << (numDataPoints * dayInterval / 365) << " years\n";
		cout << "Daily interpolation will generate approximately " << (numDataPoints * dayInterval) << " output points\n\n";

		// Read input data once for all tests
		vector<chrono::sys_days> inputDates;
		vector<double> inputRates;
		ReadCSV(inputFile, inputDates, inputRates);

		vector<TimingResult> results;

		cout << "Running performance tests...\n\n";

		// Test 1: Piecewise Constant with Linear Search (Multiple Vectors)
		{
			PiecewiseConstantDate curve(inputDates, inputRates, SearchMethod::Linear);
			auto result = PerformanceTest::TestInterpolation(
				inputFile,
				"output_pc_linear.csv",
				&curve,
				"PC + Linear Search (Multiple Vectors)"
			);
			results.push_back(result);
		}

		// Test 2: Piecewise Constant with Binary Search (Multiple Vectors)
		{
			PiecewiseConstantDate curve(inputDates, inputRates, SearchMethod::Binary);
			auto result = PerformanceTest::TestInterpolation(
				inputFile,
				"output_pc_binary.csv",
				&curve,
				"PC + Binary Search (Multiple Vectors)"
			);
			results.push_back(result);
		}

		// Test 3: Linear Interpolation with Linear Search (Multiple Vectors)
		{
			LinearDate curve(inputDates, inputRates, SearchMethod::Linear);
			auto result = PerformanceTest::TestInterpolation(
				inputFile,
				"output_linear_linear.csv",
				&curve,
				"Linear + Linear Search (Multiple Vectors)"
			);
			results.push_back(result);
		}

		// Test 4: Linear Interpolation with Binary Search (Multiple Vectors)
		{
			LinearDate curve(inputDates, inputRates, SearchMethod::Binary);
			auto result = PerformanceTest::TestInterpolation(
				inputFile,
				"output_linear_binary.csv",
				&curve,
				"Linear + Binary Search (Multiple Vectors)"
			);
			results.push_back(result);
		}

		// Test 5: Linear Interpolation with Map
		{
			LinearDateMap curve(inputDates, inputRates);
			auto result = PerformanceTest::TestInterpolation(
				inputFile,
				"output_linear_map.csv",
				&curve,
				"Linear + Map (std::map)"
			);
			results.push_back(result);
		}

		// Test 6: Linear Interpolation with Single Vector of Objects
		{
			LinearDateVector curve(inputDates, inputRates);
			auto result = PerformanceTest::TestInterpolation(
				inputFile,
				"output_linear_vector.csv",
				&curve,
				"Linear + Binary Search (Vector of Objects)"
			);
			results.push_back(result);
		}

		// Print comparison results
		PerformanceTest::PrintResults(results);

		cout << "\n" << string(100, '=') << "\n";
		cout << "KEY FINDINGS:\n";
		cout << string(100, '=') << "\n";

		// Find best in each category
		auto bestInterp = results[0];
		auto bestSearch = results[0];
		auto bestDataStruct = results[0];

		for (const auto& r : results) {
			if (r.interpolateTimeMs < bestInterp.interpolateTimeMs)
				bestInterp = r;
			if (r.totalTimeMs < bestSearch.totalTimeMs)
				bestSearch = r;
		}

		cout << "\nFastest Interpolation: " << bestInterp.description 
			 << " (" << bestInterp.interpolateTimeMs << " ms)\n";
		cout << "Fastest Overall: " << bestSearch.description 
			 << " (" << bestSearch.totalTimeMs << " ms)\n";

		cout << "\nOutput files generated:\n";
		cout << "  - output_pc_linear.csv\n";
		cout << "  - output_pc_binary.csv\n";
		cout << "  - output_linear_linear.csv\n";
		cout << "  - output_linear_binary.csv\n";
		cout << "  - output_linear_map.csv\n";
		cout << "  - output_linear_vector.csv\n";

	}
	catch (const exception& e)
	{
		cerr << "Error: " << e.what() << endl;
		return 1;
	}

	return 0;
}
