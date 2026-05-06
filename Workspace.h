/**
 * @file Workspace.h
 * @brief Named matrix workspace - stores matrices by name and evaluates commands
 */

#ifndef WORKSPACE_H
#define WORKSPACE_H

#include <map>
#include <string>
#include <sstream>
#include <iostream>
#include "Matrix.h"

namespace qc
{
    class Workspace
    {
    private:
        std::map<std::string, Matrix> store;

        // Parse "RxC" string into rows/cols, returns false on failure
        bool ParseSize(const std::string& sizeStr, size_t& rows, size_t& cols) const;

        // Fetch a matrix by name, throws if not found
        const Matrix& Get(const std::string& name) const;

        // Fetch by name — if missing, prompt user to create it on the spot
        const Matrix& GetOrCreate(const std::string& name);

        // Prompt user for size + values and store under name
        void CreateMatrix(const std::string& name);

        // Print one matrix nicely with its name
        void PrintOne(const std::string& name) const;

    public:
        // Run one command line, returns false if user typed "exit"
        bool Run(const std::string& line);

        // Print the full help text
        static void PrintHelp();
    };

} // namespace qc

#endif // WORKSPACE_H
