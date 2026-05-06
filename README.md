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

---

# Interactive Matrix Calculator

## Overview
A command-line matrix workspace where matrices are stored by name and can be used in expressions. Missing matrices are created on the spot — just type an operation and if a matrix doesn't exist yet, the program will prompt you to define it.

## Features
- **Arbitrary sizes** — any `RxC` e.g. `2x5`, `4x3`, `10x10`
- **Named workspace** — store results under any name and reuse them
- **Auto-prompt** — reference a matrix that doesn't exist and it asks you to create it inline
- **Full operation set** — addition, subtraction, multiplication, transpose, inverse, determinant
- **Compound shortcuts** — OLS, Gram matrix, Projection matrix

## Files
- `Matrix.h/cpp` — Matrix class with `+`, `-`, `*`, transpose, inverse, determinant, `<<`
- `Workspace.h/cpp` — Named matrix store and command interpreter
- `matrix_main.cpp` — Interactive REPL entry point

## Usage

### Compile
```bash
cl /std:c++20 /EHsc matrix_main.cpp Matrix.cpp Workspace.cpp /Fe:matrix_main.exe
```

### Run
```bash
./matrix_main.exe
```

### Commands
```
new <name> <RxC>          Create a matrix and enter values
                           e.g.  new X 3x2

show                      List all matrices in workspace
show <name>               Print one matrix
del  <name>               Remove a matrix
clear                     Remove all matrices

<res> = <A> + <B>         Addition
<res> = <A> - <B>         Subtraction
<res> = <A> * <B>         Multiplication
<res> = transpose <A>     Transpose
<res> = inverse   <A>     Inverse  (square matrices only)
det <A>                   Print determinant (square matrices only)

<res> = ols <X> <Y>       OLS coefficients: (X^T X)^-1 X^T Y
<res> = gram <X>          Gram matrix:       X^T X
<res> = proj <X>          Projection matrix: X (X^T X)^-1 X^T

help                      Show all commands
exit                      Quit
```

### Example Session
```
> new A 2x3
> new B 3x2
> C = A * B
> T = transpose A
> det M
> beta = ols X Y
> show
> show beta
```

### Auto-prompt Example
If `A` and `B` don't exist yet, you can still type:
```
> C = A * B
  'A' not found. Enter size (RxC): 2x3
  Enter 2x3 values for A (row by row):
    [0][0] = 1  ...
  A stored.
  'B' not found. Enter size (RxC): 3x2
  ...
C  (2x2):
  [    58.00     64.00 ]
  [   139.00    154.00 ]
```

### OLS Example (Linear Regression)
```
> new X 4x2        # design matrix: intercept + predictor
  1 1
  1 2
  1 3
  1 4
> new Y 4x1        # response vector
  2
  4
  5
  4
> beta = ols X Y   # computes (X^T X)^-1 X^T Y
beta  (2x1):
  [     2.00 ]     # intercept
  [     0.70 ]     # slope
```

## Requirements
- C++20 compiler (MSVC 2019+, GCC 11+, Clang 13+)

## License

This is a demonstration project for educational purposes.
