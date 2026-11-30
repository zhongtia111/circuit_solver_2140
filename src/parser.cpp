// Tianhong Zhong EECE2140
// parser.cpp: T1, T2 netlist input. Turns netlist text into Component objects in a Circuit.
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include "parser.h"

using namespace std;

// T1 Tianhong: true if text is a whole integer, such as "0" or "12" (not "1.5" or "abc")
static bool toInt(const string& text, int& result) {
    try {
        size_t used = 0;
        result = stoi(text, &used);
        return used == text.size();
    } catch (...) {
        return false;
    }
}

// T1 Tianhong: true if text is a whole number, such as "1000", "0.002" or "1e3"
static bool toDouble(const string& text, double& result) {
    try {
        size_t used = 0;
        result = stod(text, &used);
        return used == text.size();
    } catch (...) {
        return false;
    }
}

Parser::Parser() : lineNumber(0) {}

// T1 Tianhong: reads one "Name NodeA NodeB Value" line and adds it to the circuit.
// Blank lines and comments (# to the end of the line) are skipped and count as success.
// Returns false and sets lastError if the line is badly formatted.
bool Parser::parseLine(const string& line, Circuit& circuit) {
    lastError.clear();
    string text = line.substr(0, line.find('#'));

    istringstream fields(text);
    string name, nodeAText, nodeBText, valueText, extra;
    if (!(fields >> name)) {
        return true;
    }
    if (!(fields >> nodeAText >> nodeBText >> valueText)) {
        lastError = "expected 4 fields \"Name NodeA NodeB Value\", got \"" + line + "\"";
        return false;
    }
    if (fields >> extra) {
        lastError = "too many fields, expected \"Name NodeA NodeB Value\"";
        return false;
    }

    int nodeA = 0;
    int nodeB = 0;
    double value = 0.0;
    if (!toInt(nodeAText, nodeA)) {
        lastError = name + ": node \"" + nodeAText + "\" is not a whole number";
        return false;
    }
    if (!toInt(nodeBText, nodeB)) {
        lastError = name + ": node \"" + nodeBText + "\" is not a whole number";
        return false;
    }
    if (!toDouble(valueText, value)) {
        lastError = name + ": value \"" + valueText + "\" is not a number";
        return false;
    }

    // The first letter of the name sets the type. Unknown letters are left for the validator to report.
    char type = static_cast<char>(toupper(static_cast<unsigned char>(name[0])));
    circuit.addComponent(Component(name, type, nodeA, nodeB, value));
    return true;
}

// T1 Tianhong: loads a whole netlist file into circuit. Every bad line is reported with its
// line number. If the file cannot be opened or any line is bad, circuit is left unchanged.
bool Parser::loadFromFile(const string& filename, Circuit& circuit) {
    ifstream file(filename);
    if (!file) {
        lastError = "could not open file \"" + filename + "\"";
        return false;
    }

    Circuit loaded;
    int badLines = 0;
    string line;
    lineNumber = 0;
    while (getline(file, line)) {
        lineNumber++;
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();  // files saved on Windows end each line with \r\n
        }
        if (!parseLine(line, loaded)) {
            cout << "  Line " << lineNumber << ": " << lastError << "\n";
            badLines++;
        }
    }

    if (badLines > 0) {
        lastError = to_string(badLines) + " bad line(s) in \"" + filename + "\"";
        return false;
    }
    lastError.clear();
    circuit = loaded;
    return true;
}

// T2 Tianhong: reads netlist lines typed by the user until a blank line or "end".
// A bad line is reported and skipped so the user can type it again.
// Returns false (circuit unchanged) if no components were entered.
bool Parser::readFromTerminal(istream& in, Circuit& circuit) {
    Circuit entered;
    string line;
    lineNumber = 0;
    while (true) {
        cout << "> ";
        if (!getline(in, line)) {
            break;
        }
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        string word;
        istringstream check(line);
        if (!(check >> word) || word == "end" || word == "END") {
            break;
        }
        lineNumber++;
        if (!parseLine(line, entered)) {
            cout << "  Skipped: " << lastError << ". Type the line again.\n";
        }
    }

    if (entered.getComponents().empty()) {
        lastError = "no components entered";
        return false;
    }
    lastError.clear();
    circuit = entered;
    return true;
}

// T1 Tianhong: returns the message from the last call that failed
const string& Parser::getLastError() const {
    return lastError;
}
