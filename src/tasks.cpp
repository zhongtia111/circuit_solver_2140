// Jayden Tran EECE2140
// tasks.cpp: T12 task functions. One function per menu option, called from the switch in main.cpp.
#include <iostream>
#include <string>
#include <vector>
#include "tasks.h"
#include "circuit.h"
#include "parser.h"
#include "validate.h"
#include "output.h"
#include "solver.h"

using namespace std;

// T12 Jayden: the loaded circuit and the latest results, shared by every task
Circuit circuit;
vector<double> nodeVoltages;
vector<double> branchCurrents;
vector<double> powers;
bool solved = false;

// T1 Tianhong: asks for a file name, loads that netlist, and clears old results
void task1() {
    cout << "Enter netlist file name (for example tests/example.txt): ";
    cin >> ws;  // skip the newline left over from the menu choice
    string filename;
    getline(cin, filename);

    Parser parser;
    if (!parser.loadFromFile(filename, circuit)) {
        cout << "Error: " << parser.getLastError() << ". The current circuit was not changed.\n";
        return;
    }
    solved = false;
    cout << "Loaded " << circuit.getComponents().size() << " component(s) from " << filename << ".\n";
}

// T2 Tianhong: reads a netlist typed into the terminal, one component per line
void task2() {
    cout << "Type one component per line as: Name NodeA NodeB Value  (node 0 is ground)\n";
    cout << "Press Enter on an empty line or type \"end\" when finished.\n";
    cin.ignore(1000, '\n');  // skip the newline left over from the menu choice

    Parser parser;
    if (!parser.readFromTerminal(cin, circuit)) {
        cout << "Error: " << parser.getLastError() << ". The current circuit was not changed.\n";
        return;
    }
    solved = false;
    cout << "Loaded " << circuit.getComponents().size() << " component(s) from the terminal.\n";
}

// T3 Tianhong: prints the loaded circuit, or "No circuit loaded."
void task3() {
    circuit.print();
}

// T4 Jayden: validates the loaded circuit and lists any errors
void task4() {
    Validator validator;
    if (validator.validateCircuit(circuit)) {
        cout << "Circuit is valid.\n";
    } else {
        cout << "Circuit has " << validator.getErrors().size() << " error(s):\n";
        for (const string& error : validator.getErrors()) {
            cout << "  - " << error << "\n";
        }
    }
}

// T5 Joseph: validates, then solves the circuit and stores the results
void task5() {
    Validator validator;
    if (!validator.validateCircuit(circuit)) {
        cout << "Cannot solve. Fix these first:\n";
        for (const string& error : validator.getErrors()) {
            cout << "  - " << error << "\n";
        }
        solved = false;
        return;
    }

    Solver solver;
    solver.buildNodalMatrix(circuit);
    if (!solver.gaussianElimination()) {
        cout << "Circuit cannot be solved. Check for a floating node or a loop of only voltage sources.\n";
        solved = false;
        return;
    }
    solver.computeBranchCurrents(circuit);
    solver.computePower(circuit);

    nodeVoltages = solver.getNodeVoltages();
    branchCurrents = solver.getBranchCurrents();
    powers = solver.getPowers();
    solved = true;
    cout << "Circuit solved. Choose option 6 to see the results.\n";
}

// T6B Jayden: shows the results table, or asks the user to solve first
void task6() {
    if (!solved) {
        cout << "No results yet. Solve the circuit first (option 5).\n";
        return;
    }
    Output output;
    output.printResults(circuit, nodeVoltages, branchCurrents, powers);
}

// T7 Jayden: loads the built-in example circuit and clears old results
void task7() {
    circuit = Circuit();
    circuit.addComponent(Component("V1", 'V', 1, 0, 10.0));
    circuit.addComponent(Component("R1", 'R', 1, 2, 1000.0));
    circuit.addComponent(Component("R2", 'R', 2, 0, 2000.0));
    circuit.addComponent(Component("R3", 'R', 2, 0, 2000.0));
    solved = false;
    cout << "Loaded example circuit:\n";
    cout << "  V1 1 0 10\n";
    cout << "  R1 1 2 1000\n";
    cout << "  R2 2 0 2000\n";
    cout << "  R3 2 0 2000\n";
}
