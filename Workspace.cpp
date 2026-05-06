/**
 * @file Workspace.cpp
 * @brief Implementation of Workspace command interpreter
 */

#include "Workspace.h"
#include <algorithm>
#include <cctype>
#include <iomanip>

namespace qc
{
    // -----------------------------------------------------------------------
    // Internal helpers
    // -----------------------------------------------------------------------
    static std::string Trim(const std::string& s)
    {
        size_t start = s.find_first_not_of(" \t\r\n");
        size_t end   = s.find_last_not_of(" \t\r\n");
        return (start == std::string::npos) ? "" : s.substr(start, end - start + 1);
    }

    static std::vector<std::string> Split(const std::string& s)
    {
        std::vector<std::string> tokens;
        std::istringstream ss(s);
        std::string tok;
        while (ss >> tok) tokens.push_back(tok);
        return tokens;
    }

    bool Workspace::ParseSize(const std::string& sizeStr, size_t& rows, size_t& cols) const
    {
        // Expect format  "RxC"  e.g. "3x4"
        auto pos = sizeStr.find('x');
        if (pos == std::string::npos) return false;
        try
        {
            rows = std::stoul(sizeStr.substr(0, pos));
            cols = std::stoul(sizeStr.substr(pos + 1));
            return rows > 0 && cols > 0;
        }
        catch (...) { return false; }
    }

    const Matrix& Workspace::Get(const std::string& name) const
    {
        auto it = store.find(name);
        if (it == store.end())
            throw std::runtime_error("Unknown matrix '" + name + "'");
        return it->second;
    }

    void Workspace::CreateMatrix(const std::string& name)
    {
        size_t rows, cols;
        while (true)
        {
            std::cout << "  '" << name << "' not found. Enter size (RxC): ";
            std::string sizeStr;
            if (!std::getline(std::cin, sizeStr))
                throw std::runtime_error("Input stream closed while creating '" + name + "'");
            if (ParseSize(Trim(sizeStr), rows, cols)) break;
            std::cout << "  Invalid format, use e.g. 3x2\n";
        }

        Matrix m(rows, cols);
        std::cout << "  Enter " << rows << "x" << cols << " values for " << name << " (row by row):\n";
        for (size_t r = 0; r < rows; ++r)
            for (size_t c = 0; c < cols; ++c)
            {
                std::cout << "    [" << r << "][" << c << "] = ";
                std::string val;
                if (!std::getline(std::cin, val))
                    throw std::runtime_error("Input stream closed while entering values for '" + name + "'");
                try { m(r, c) = std::stod(Trim(val)); }
                catch (...) { m(r, c) = 0.0; }
            }

        store[name] = m;
        std::cout << "  " << name << " stored.\n";
    }

    const Matrix& Workspace::GetOrCreate(const std::string& name)
    {
        if (store.find(name) == store.end())
            CreateMatrix(name);
        return store.at(name);
    }

    void Workspace::PrintOne(const std::string& name) const
    {
        const Matrix& m = Get(name);
        std::cout << name << "  (" << m.Rows() << "x" << m.Cols() << "):" << m;
    }

    // -----------------------------------------------------------------------
    // Help
    // -----------------------------------------------------------------------
    void Workspace::PrintHelp()
    {
        std::cout << R"(
Commands
--------
  new <name> <RxC>          Create matrix, enter values interactively
                             e.g.  new X 3x2

  show                      List all matrices in workspace
  show <name>               Print one matrix
  del  <name>               Remove matrix from workspace
  clear                     Remove all matrices

  <res> = <A> + <B>         Addition
  <res> = <A> - <B>         Subtraction
  <res> = <A> * <B>         Multiplication
  <res> = transpose <A>     Transpose
  <res> = inverse   <A>     Inverse  (square only)
  det <A>                   Print determinant  (square only)

Compound shortcuts
------------------
  <res> = ols <X> <Y>       OLS coefficients  (X^T X)^-1 X^T Y
  <res> = gram <X>          Gram matrix        X^T X
  <res> = proj <X>          Projection matrix  X (X^T X)^-1 X^T

  help                      Show this message
  exit                      Quit
)";
    }

    // -----------------------------------------------------------------------
    // Command dispatcher
    // -----------------------------------------------------------------------
    bool Workspace::Run(const std::string& rawLine)
    {
        std::string line = Trim(rawLine);
        if (line.empty() || line[0] == '#') return true;   // blank / comment

        auto tokens = Split(line);
        if (tokens.empty()) return true;

        std::string cmd = tokens[0];

        // ---- exit ----
        if (cmd == "exit" || cmd == "quit") return false;

        // ---- help ----
        if (cmd == "help") { PrintHelp(); return true; }

        // ---- new <name> <RxC> ----
        if (cmd == "new")
        {
            if (tokens.size() < 3)
                { std::cout << "Usage: new <name> <RxC>\n"; return true; }

            size_t rows, cols;
            if (!ParseSize(tokens[2], rows, cols))
                { std::cout << "Invalid size '" << tokens[2] << "' — use format RxC e.g. 3x2\n"; return true; }

            Matrix m(rows, cols);
            std::cout << "Enter " << rows << "x" << cols << " values for " << tokens[1]
                      << " (row by row):\n";
            for (size_t r = 0; r < rows; ++r)
                for (size_t c = 0; c < cols; ++c)
                {
                    std::cout << "  [" << r << "][" << c << "] = ";
                    if (!(std::cin >> m(r, c))) { m(r, c) = 0.0; }
                }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            store[tokens[1]] = m;
            std::cout << tokens[1] << " stored.\n";
            return true;
        }

        // ---- show ----
        if (cmd == "show")
        {
            if (tokens.size() == 1)
            {
                if (store.empty()) { std::cout << "Workspace is empty.\n"; return true; }
                std::cout << "\nWorkspace (" << store.size() << " matrices):\n";
                for (const auto& kv : store)
                    std::cout << "  " << kv.first
                              << "  " << kv.second.Rows() << "x" << kv.second.Cols() << "\n";
                std::cout << "\n";
            }
            else
            {
                try { PrintOne(tokens[1]); }
                catch (const std::exception& e) { std::cout << e.what() << "\n"; }
            }
            return true;
        }

        // ---- del <name> ----
        if (cmd == "del")
        {
            if (tokens.size() < 2) { std::cout << "Usage: del <name>\n"; return true; }
            if (store.erase(tokens[1]))
                std::cout << tokens[1] << " removed.\n";
            else
                std::cout << "'" << tokens[1] << "' not found.\n";
            return true;
        }

        // ---- clear ----
        if (cmd == "clear") { store.clear(); std::cout << "Workspace cleared.\n"; return true; }

        // ---- det <A> ----
        if (cmd == "det")
        {
            if (tokens.size() < 2) { std::cout << "Usage: det <name>\n"; return true; }
            try
            {
                double d = GetOrCreate(tokens[1]).Determinant();
                std::cout << "det(" << tokens[1] << ") = " << d << "\n";
            }
            catch (const std::exception& e) { std::cout << "Error: " << e.what() << "\n"; }
            return true;
        }

        // ---- <result> = <expression> ----
        // Find '=' token
        auto eqIt = std::find(tokens.begin(), tokens.end(), "=");
        if (eqIt != tokens.end())
        {
            std::string resName = tokens[0];
            if (resName == "=")
                { std::cout << "Missing result name before '='\n"; return true; }

            std::vector<std::string> rhs(eqIt + 1, tokens.end());
            if (rhs.empty())
                { std::cout << "Missing expression after '='\n"; return true; }

            try
            {
                Matrix result;

                // --- unary: transpose / inverse ---
                if (rhs[0] == "transpose" && rhs.size() == 2)
                    result = GetOrCreate(rhs[1]).Transpose();

                else if (rhs[0] == "inverse" && rhs.size() == 2)
                    result = GetOrCreate(rhs[1]).Inverse();

                // --- shortcuts (checked before binary to avoid name clash) ---
                else if (rhs[0] == "ols" && rhs.size() == 3)
                {
                    // (X^T X)^-1 X^T Y
                    const Matrix& X = GetOrCreate(rhs[1]);
                    const Matrix& Y = GetOrCreate(rhs[2]);
                    Matrix Xt  = X.Transpose();
                    Matrix XtX = Xt * X;
                    Matrix XtY = Xt * Y;
                    result = XtX.Inverse() * XtY;
                    std::cout << "Computed (X^T X)^-1 X^T Y  [OLS coefficients]\n";
                }

                else if (rhs[0] == "gram" && rhs.size() == 2)
                {
                    // X^T X
                    const Matrix& X = GetOrCreate(rhs[1]);
                    result = X.Transpose() * X;
                    std::cout << "Computed X^T X  [Gram matrix]\n";
                }

                else if (rhs[0] == "proj" && rhs.size() == 2)
                {
                    // X (X^T X)^-1 X^T
                    const Matrix& X = GetOrCreate(rhs[1]);
                    Matrix Xt  = X.Transpose();
                    Matrix XtX = Xt * X;
                    result = X * XtX.Inverse() * Xt;
                    std::cout << "Computed X (X^T X)^-1 X^T  [Projection matrix]\n";
                }

                // --- binary: A op B ---
                else if (rhs.size() == 3)
                {
                    const Matrix& A = GetOrCreate(rhs[0]);
                    const std::string& op = rhs[1];
                    const Matrix& B = GetOrCreate(rhs[2]);

                    if      (op == "+") result = A + B;
                    else if (op == "-") result = A - B;
                    else if (op == "*") result = A * B;
                    else throw std::runtime_error("Unknown operator '" + op + "'");
                }

                else
                {
                    std::cout << "Unknown expression. Type 'help' for commands.\n";
                    return true;
                }

                store[resName] = result;
                PrintOne(resName);
            }
            catch (const std::exception& e)
            {
                std::cout << "Error: " << e.what() << "\n";
            }
            return true;
        }

        std::cout << "Unknown command '" << cmd << "'. Type 'help' for commands.\n";
        return true;
    }

} // namespace qc
