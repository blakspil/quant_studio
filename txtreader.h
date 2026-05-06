/**
 * @file txtreader.h
 * @brief Text file reader for curve data
 * 
 * Provides functionality to read x and y values from a text file.
 */

#ifndef TXTREADER_H
#define TXTREADER_H

#include <vector>
#include <string>

namespace qc
{
    /**
     * @brief Reads x and y values from a text file
     * @param filename Path to the file
     * @param xValues Vector to store x values
     * @param yValues Vector to store y values
     * @return true if successful, false otherwise
     */
    bool txtreader(const std::string& filename, 
                   std::vector<double>& xValues, 
                   std::vector<double>& yValues);
}

#endif // TXTREADER_H
