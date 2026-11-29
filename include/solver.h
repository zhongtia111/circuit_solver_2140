// Joseph Gereige EECE2140
#ifndef SOLVER_H
#define SOLVER_H

#include <vector>
#include "circuit.h"

class Solver {
private:
    std::vector<std::vector<double>> matrix;
    std::vector<double> rhs;
    std::vector<double> solution;
    std::vector<double> nodeVoltages;
    std::vector<double> branchCurrents;
    std::vector<double> powers;
    bool singular;

public:
    Solver();
    void buildNodalMatrix(const Circuit& circuit);
    bool gaussianElimination();
    bool isSingular() const;
    void computeBranchCurrents(const Circuit& circuit);
    void computePower(const Circuit& circuit);
    const std::vector<double>& getNodeVoltages() const;
    const std::vector<double>& getBranchCurrents() const;
    const std::vector<double>& getPowers() const;
};

#endif
