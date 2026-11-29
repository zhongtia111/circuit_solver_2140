// Jayden Tran EECE2140
// validate.cpp: T4 input validation. Checks a circuit for problems before it is solved.
#include <sstream>
#include <string>
#include "validate.h"

using namespace std;

// T4 Jayden: runs every check and returns true if the circuit has no errors
bool Validator::validateCircuit(const Circuit& circuit) {
    errors.clear();
    if (circuit.getComponents().empty()) {
        errors.push_back("Circuit is empty. Load a netlist first.");
        return false;
    }
    hasGroundNode(circuit);
    checkValues(circuit);
    checkNodes(circuit);
    checkNames(circuit);
    return errors.empty();
}

// T4 Jayden: checks that at least one component connects to node 0
bool Validator::hasGroundNode(const Circuit& circuit) {
    for (const Component& c : circuit.getComponents()) {
        if (c.getNodeA() == 0 || c.getNodeB() == 0) {
            return true;
        }
    }
    errors.push_back("No ground node. At least one component must connect to node 0.");
    return false;
}

// T4 Jayden: checks for unknown component types and resistances that are not positive
bool Validator::checkValues(const Circuit& circuit) {
    bool ok = true;
    for (const Component& c : circuit.getComponents()) {
        char type = c.getType();
        if (type != 'R' && type != 'V' && type != 'I') {
            errors.push_back(c.getName() + ": unknown component type '" + string(1, type) + "' (use R, V, or I).");
            ok = false;
        } else if (type == 'R' && c.getValue() <= 0) {
            ostringstream message;
            message << c.getName() << ": resistance must be greater than 0 ohms (got " << c.getValue() << ").";
            errors.push_back(message.str());
            ok = false;
        }
    }
    return ok;
}

// T4 Jayden: checks for negative nodes, both ends on one node, and skipped node numbers (Issue #3)
void Validator::checkNodes(const Circuit& circuit) {
    int highest = 0;
    for (const Component& c : circuit.getComponents()) {
        if (c.getNodeA() < 0 || c.getNodeB() < 0) {
            errors.push_back(c.getName() + ": node numbers cannot be negative.");
        } else if (c.getNodeA() == c.getNodeB()) {
            errors.push_back(c.getName() + ": both ends connect to node " + to_string(c.getNodeA()) + ".");
        }
        if (c.getNodeA() > highest) highest = c.getNodeA();
        if (c.getNodeB() > highest) highest = c.getNodeB();
    }
    vector<bool> used(highest + 1, false);
    for (const Component& c : circuit.getComponents()) {
        if (c.getNodeA() >= 0) used[c.getNodeA()] = true;
        if (c.getNodeB() >= 0) used[c.getNodeB()] = true;
    }
    for (int node = 1; node <= highest; node++) {
        if (!used[node]) {
            errors.push_back("Node " + to_string(node) + " is missing. Number nodes 1, 2, 3, ... with no gaps.");
        }
    }
}

// T4 Jayden: checks that no two components share a name
void Validator::checkNames(const Circuit& circuit) {
    const vector<Component>& components = circuit.getComponents();
    for (size_t i = 0; i < components.size(); i++) {
        for (size_t j = 0; j < i; j++) {
            if (components[i].getName() == components[j].getName()) {
                errors.push_back(components[i].getName() + ": name is used more than once.");
                break;
            }
        }
    }
}

// T4 Jayden: returns the list of errors from the last validateCircuit() call
const vector<string>& Validator::getErrors() const {
    return errors;
}
