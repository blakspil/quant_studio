# Curve Interpolation Performance Benchmark

## Overview
This project provides a comprehensive performance comparison of different curve interpolation methods and data structures for financial rate curves with date-based lookups.

## Features

### Interpolation Methods
- **Piecewise Constant**: Step-wise constant interpolation
- **Linear**: Linear interpolation between points

### Search Algorithms
- **Linear Search**: O(n) sequential search through data points
- **Binary Search**: O(log n) efficient search for sorted data

### Data Structures
- **Multiple Vectors**: Separate vectors for dates and rates
- **std::map**: Map container for date-rate pairs
- **Vector of Objects**: Single vector containing DataPoint objects

### Performance Measurements
The framework measures timing in milliseconds for:
1. **CSV Loading**: Reading input data from file
2. **Interpolation**: Computing daily interpolated values
3. **CSV Writing**: Writing results to output file

## Files Structure

### Core Components
- `AbstractCurve.h` - Abstract base class for interpolation
- `DateCurve.h/cpp` - Base class using multiple vectors
- `DateCurveMap.h/cpp` - Implementation using std::map
- `DateCurveVector.h/cpp` - Implementation using vector of objects
- `DataPoint.h` - Data structure for date-rate pairs

### Interpolation Classes
- `PiecewiseConstantDate.h/cpp` - Piecewise constant interpolation
- `LinearDate.h/cpp` - Linear interpolation

### I/O and Testing
- `CSVReader.h/cpp` - CSV file reading/writing with date parsing
- `PerformanceTest.h/cpp` - Timing and benchmarking framework
- `main.cpp` - Main program running all benchmarks

## Usage

### Compile and Run
```bash
# Compile (requires C++20 for chrono calendar features)
g++ -std=c++20 -O2 *.cpp -o benchmark

# Run
./benchmark
```

### Input Format
CSV file with two columns:
```
Date,Rate
2020-01-01,0.025
2020-01-31,0.026
2020-03-01,0.027
```

### Output
- Multiple CSV files with daily interpolated values
- Performance comparison table showing timing for each configuration
- Analysis of fastest methods

## Performance Test Configuration

The default test generates:
- **500 input data points** (one every 30 days)
- **~15,000 output points** (daily interpolation)
- **~41 years** of date coverage

Adjust in `main.cpp`:
```cpp
const int numDataPoints = 500;  // Number of input points
const int dayInterval = 30;     // Days between points
```

## Expected Results

### Typical Performance Rankings (fastest to slowest):

**Interpolation:**
1. Piecewise Constant (no calculation overhead)
2. Linear (simple arithmetic)

**Search Method:**
1. Binary Search O(log n) - significantly faster for large datasets
2. Linear Search O(n) - acceptable only for small datasets

**Data Structure:**
1. Multiple Vectors - best cache locality
2. Vector of Objects - good performance
3. std::map - slower due to tree structure overhead

## Key Insights

### When to Use Each Method

**Multiple Vectors + Binary Search:**
- Best overall performance
- Ideal for financial applications
- Excellent cache locality

**std::map:**
- Use when data is frequently inserted/deleted
- Good for dynamic datasets
- Automatic sorting

**Vector of Objects:**
- Good compromise
- Better code organization
- Minimal performance overhead vs multiple vectors

## C++ Chrono Features Used

- `std::chrono::sys_days` - Type-safe date representation
- `std::chrono::year_month_day` - Calendar date parsing
- `std::chrono::high_resolution_clock` - Precise timing measurements
- `std::chrono::duration` - Time duration calculations

## Requirements

- C++20 compiler (GCC 11+, Clang 13+, MSVC 2019+)
- Standard Library support for `<chrono>` calendar features

## License

This is a demonstration project for educational purposes.
