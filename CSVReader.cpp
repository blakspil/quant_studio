/**
 * @file CSVReader.cpp
 * @brief Implementation of CSV reader/writer
 */

#include "CSVReader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>

namespace qc
{
    std::chrono::sys_days ParseDate(const std::string& dateStr)
    {
        std::istringstream ss(dateStr);
        int year, month, day;
        char dash1, dash2;

        ss >> year >> dash1 >> month >> dash2 >> day;

        if (ss.fail() || dash1 != '-' || dash2 != '-')
        {
            throw std::invalid_argument("Invalid date format: " + dateStr);
        }

        return std::chrono::year_month_day{
            std::chrono::year{year},
            std::chrono::month{static_cast<unsigned>(month)},
            std::chrono::day{static_cast<unsigned>(day)}
        };
    }

    std::string FormatDate(const std::chrono::sys_days& date)
    {
        auto ymd = std::chrono::year_month_day{date};
        std::ostringstream oss;
        oss << static_cast<int>(ymd.year()) << '-'
            << std::setw(2) << std::setfill('0') << static_cast<unsigned>(ymd.month()) << '-'
            << std::setw(2) << std::setfill('0') << static_cast<unsigned>(ymd.day());
        return oss.str();
    }

    bool ReadCSV(const std::string& filename,
                 std::vector<std::chrono::sys_days>& dates,
                 std::vector<double>& rates)
    {
        dates.clear();
        rates.clear();

        std::ifstream file(filename);
        if (!file.is_open())
        {
            std::cerr << "Error: Could not open file " << filename << std::endl;
            return false;
        }

        std::string line;
        bool firstLine = true;

        while (std::getline(file, line))
        {
            if (line.empty())
                continue;

            // Skip header line
            if (firstLine)
            {
                firstLine = false;
                if (line.find("Date") != std::string::npos || line.find("date") != std::string::npos)
                    continue;
            }

            std::istringstream iss(line);
            std::string dateStr, rateStr;

            if (std::getline(iss, dateStr, ',') && std::getline(iss, rateStr))
            {
                try
                {
                    auto date = ParseDate(dateStr);
                    double rate = std::stod(rateStr);
                    dates.push_back(date);
                    rates.push_back(rate);
                }
                catch (const std::exception& e)
                {
                    std::cerr << "Warning: Skipping invalid line: " << line << " (" << e.what() << ")" << std::endl;
                }
            }
        }

        file.close();

        if (dates.empty())
        {
            std::cerr << "Error: No valid data found in file" << std::endl;
            return false;
        }

        return true;
    }

    bool WriteCSV(const std::string& filename,
                  const std::vector<std::chrono::sys_days>& dates,
                  const std::vector<double>& rates)
    {
        std::ofstream file(filename);
        if (!file.is_open())
        {
            std::cerr << "Error: Could not open file for writing: " << filename << std::endl;
            return false;
        }

        file << "Date,Rate\n";

        for (size_t i = 0; i < dates.size(); ++i)
        {
            file << FormatDate(dates[i]) << "," << std::fixed << std::setprecision(6) << rates[i] << "\n";
        }

        file.close();
        return true;
    }
}
