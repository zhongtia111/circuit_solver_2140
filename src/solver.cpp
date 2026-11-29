// Joseph Gereige EECE2140
#include <cmath>
#include "solver.h"

using namespace std;

// T5 Joseph
Solver::Solver() : singular(false) {}

// T5 Joseph: nodal equations, plus one extra row for each voltage source
void Solver::buildNodalMatrix(const Circuit& circuit) {
    const vector<Component>& components = circuit.getComponents();
    int n = circuit.getNodeCount();
    int sources = 0;
    for (const Component& c : components) {
        if (c.getType() == 'V') {
            sources++;
        }
    }

    int size = n + sources;
    matrix.assign(size, vector<double>(size, 0.0));
    rhs.assign(size, 0.0);

    int row = n;
    for (const Component& c : components) {
        int a = c.getNodeA() - 1;
        int b = c.getNodeB() - 1;

        if (c.getType() == 'R') {
            double g = 1.0 / c.getValue();
            if (a >= 0) matrix[a][a] += g;
            if (b >= 0) matrix[b][b] += g;
            if (a >= 0 && b >= 0) {
                matrix[a][b] -= g;
                matrix[b][a] -= g;
            }
        } else if (c.getType() == 'I') {
            if (a >= 0) rhs[a] += c.getValue();
            if (b >= 0) rhs[b] -= c.getValue();
        } else if (c.getType() == 'V') {
            if (a >= 0) {
                matrix[a][row] += 1;
                matrix[row][a] += 1;
            }
            if (b >= 0) {
                matrix[b][row] -= 1;
                matrix[row][b] -= 1;
            }
            rhs[row] = c.getValue();
            row++;
        }
    }

    nodeVoltages.assign(n + 1, 0.0);
    branchCurrents.clear();
    powers.clear();
    solution.clear();
    singular = false;
}

// T5 Joseph
bool Solver::gaussianElimination() {
    int size = matrix.size();
    vector<vector<double>> m = matrix;
    vector<double> r = rhs;

    for (int col = 0; col < size; col++) {
        int best = col;
        for (int i = col + 1; i < size; i++) {
            if (fabs(m[i][col]) > fabs(m[best][col])) {
                best = i;
            }
        }
        if (fabs(m[best][col]) < 1e-12) {
            singular = true;
            return false;
        }
        swap(m[col], m[best]);
        swap(r[col], r[best]);

        for (int i = col + 1; i < size; i++) {
            double factor = m[i][col] / m[col][col];
            for (int j = col; j < size; j++) {
                m[i][j] -= factor * m[col][j];
            }
            r[i] -= factor * r[col];
        }
    }

    solution.assign(size, 0.0);
    for (int i = size - 1; i >= 0; i--) {
        double sum = r[i];
        for (int j = i + 1; j < size; j++) {
            sum -= m[i][j] * solution[j];
        }
        solution[i] = sum / m[i][i];
    }

    for (size_t i = 1; i < nodeVoltages.size(); i++) {
        nodeVoltages[i] = solution[i - 1];
    }
    singular = false;
    return true;
}

// T5 Joseph
bool Solver::isSingular() const { return singular; }

// T6A Joseph: current flows from nodeA to nodeB through each part
void Solver::computeBranchCurrents(const Circuit& circuit) {
    branchCurrents.clear();
    int row = nodeVoltages.size() - 1;
    for (const Component& c : circuit.getComponents()) {
        double va = nodeVoltages[c.getNodeA()];
        double vb = nodeVoltages[c.getNodeB()];
        if (c.getType() == 'R') {
            branchCurrents.push_back((va - vb) / c.getValue());
        } else if (c.getType() == 'I') {
            branchCurrents.push_back(-c.getValue());
        } else {
            branchCurrents.push_back(solution[row]);
            row++;
        }
    }
}

// T6A Joseph: positive means absorbed
void Solver::computePower(const Circuit& circuit) {
    powers.clear();
    const vector<Component>& components = circuit.getComponents();
    for (size_t i = 0; i < components.size(); i++) {
        double va = nodeVoltages[components[i].getNodeA()];
        double vb = nodeVoltages[components[i].getNodeB()];
        powers.push_back((va - vb) * branchCurrents[i]);
    }
}

// T6A Joseph
const vector<double>& Solver::getNodeVoltages() const { return nodeVoltages; }

// T6A Joseph
const vector<double>& Solver::getBranchCurrents() const { return branchCurrents; }

// T6A Joseph
const vector<double>& Solver::getPowers() const { return powers; }
