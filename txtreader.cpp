/**
 * @file txtreader.cpp
 * @brief Implementation of text file reader
 */

#include "txtreader.h"
#include <fstream>
#include <sstream>
#include <iostream>

namespace qc
{
    bool txtreader(const std::string& filename, 
                   std::vector<double>& xValues, 
                   std::vector<double>& yValues)
    {
        xValues.clear();
        yValues.clear();

        std::ifstream file(filename);
        if (!file.is_open())
        {
            std::cerr << "Error: Could not open file " << filename << std::endl;
            return false;
        }

        std::string line;
        while (std::getline(file, line))
        {
            // Skip empty lines
            if (line.empty())
                continue;

            std::istringstream iss(line);
            double x, y;
            
            if (iss >> x >> y)
            {
                xValues.push_back(x);
                yValues.push_back(y);
            }
            else
            {
                std::cerr << "Warning: Skipping invalid line: " << line << std::endl;
            }
        }

        file.close();

        if (xValues.empty())
        {
            std::cerr << "Error: No valid data found in file" << std::endl;
            return false;
        }

        return true;
    }
}
