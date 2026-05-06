/**
 * @file matrix_main.cpp
 * @brief Interactive Matrix calculator with named workspace
 */

#include <iostream>
#include <string>
#include <limits>
#include "Workspace.h"

int main()
{
    qc::Workspace ws;

    std::cout << "Matrix Calculator  -  type 'help' for commands, 'exit' to quit\n";
    std::cout << std::string(55, '=') << "\n";

    std::string line;
    while (true)
    {
        std::cout << "\n> ";
        if (!std::getline(std::cin, line)) break;   // EOF
        if (!ws.Run(line)) break;                   // exit/quit
    }

    std::cout << "Goodbye!\n";
    return 0;
}
