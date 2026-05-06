/**
 * @file CSVReader.h
 * @brief CSV file reader for date-rate data
 */

#ifndef CSVREADER_H
#define CSVREADER_H

#include <vector>
#include <string>
#include <chrono>

namespace qc
{
    /**
     * @brief Reads dates and rates from a CSV file
     * @param filename Path to the CSV file
     * @param dates Vector to store dates
     * @param rates Vector to store rates
     * @return true if successful, false otherwise
     */
    bool ReadCSV(const std::string& filename,
                 std::vector<std::chrono::sys_days>& dates,
                 std::vector<double>& rates);

    /**
     * @brief Writes dates and rates to a CSV file
     * @param filename Path to the CSV file
     * @param dates Vector of dates
     * @param rates Vector of rates
     * @return true if successful, false otherwise
     */
    bool WriteCSV(const std::string& filename,
                  const std::vector<std::chrono::sys_days>& dates,
                  const std::vector<double>& rates);

    /**
     * @brief Parse date string in YYYY-mm-dd format
     * @param dateStr Date string
     * @return sys_days representation
     */
    std::chrono::sys_days ParseDate(const std::string& dateStr);

    /**
     * @brief Format date to YYYY-mm-dd string
     * @param date sys_days to format
     * @return formatted string
     */
    std::string FormatDate(const std::chrono::sys_days& date);
}

#endif // CSVREADER_H
