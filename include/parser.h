// Tianhong Zhong EECE2140
// parser.h: T1, T2 netlist input. Declares the Parser class.
#ifndef PARSER_H
#define PARSER_H

#include <istream>
#include <string>
#include "circuit.h"

class Parser {
private:
    int lineNumber;
    std::string lastError;

public:
    Parser();
    bool loadFromFile(const std::string& filename, Circuit& circuit);
    bool readFromTerminal(std::istream& in, Circuit& circuit);
    bool parseLine(const std::string& line, Circuit& circuit);
    const std::string& getLastError() const;
};

#endif
