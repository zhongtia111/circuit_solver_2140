# Circuit Solver

A C++ console program that analyzes DC circuits made up of resistors, independent
voltage sources, and independent current sources. You describe a circuit as a
*netlist* (typed into the terminal or loaded from a text file), and the program
builds the nodal-analysis equations, solves them with Gaussian elimination, and
reports every node voltage, branch current, and the power absorbed or delivered by
each component.

Circuit Solver is aimed at students in introductory circuits courses who want to
check hand calculations quickly.

**Course:** EECE 2140 — Computing Fundamentals for Engineers
**Team:** Jayden Tran · Joseph Gereige · Tianhong "T" Zhong

---

## Features

- Read a circuit netlist from a text file or from terminal input
- Support for resistors, independent DC voltage sources, and independent DC current sources
- Build and solve nodal-analysis equations to find all node voltages
- Compute the current through and power for every component
- Display results in a formatted table in the terminal
- Input validation with helpful error messages (bad formatting, missing ground node, invalid values, unsolvable circuits)

---

## Requirements

- A C++17 compiler (`g++`)

---

## Building

From the main folder of the repository, run:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/*.cpp -o circuit_solver
```

---

## Running

```bash
./circuit_solver
```

On Windows PowerShell, run `.\circuit_solver.exe` instead.

When the program starts, it presents a text menu. Each menu option runs exactly one
task. Tasks that are not finished yet print "not implemented yet".

```
=== Circuit Solver ===
1. Load netlist from file
2. Enter netlist from terminal
3. Display current circuit
4. Validate circuit
5. Solve circuit
6. Display results
7. Load example circuit
0. Exit
```

---

## Netlist Input Format

Each line describes one component: its name, the two nodes it connects, and its
value. Node `0` is ground. Number the other nodes 1, 2, 3, ... with no gaps.
Lines starting with `#` are comments.

```
# <Name> <NodeA> <NodeB> <Value>
V1 1 0 10        # voltage source, 10 V, NodeA is the + side
R1 1 2 1000      # resistor, 1000 ohms
I1 2 0 0.002     # current source, 2 mA pushed into NodeA
```

- The first letter of the name sets the type: `R` resistor (ohms), `V` voltage
  source (volts), `I` current source (amps).
- Currents are measured from NodeA to NodeB through the component.
- Positive power means the component absorbs power. Negative means it delivers it.

---

## Example Use

Load the built-in example (option 7), solve it (option 5), then show the results
(option 6):

```
Enter choice: 7
Loaded example circuit:
  V1 1 0 10
  R1 1 2 1000
  R2 2 0 2000
  R3 2 0 2000

Enter choice: 5
Circuit solved. Choose option 6 to see the results.

Enter choice: 6

========== Results ==========
Node Voltages
  Node 1           10.000 V
  Node 2            5.000 V

Branch Currents
  V1              -5.000 mA
  R1               5.000 mA
  R2               2.500 mA
  R3               2.500 mA

Power
  V1              50.000 mW  delivered
  R1              25.000 mW  absorbed
  R2              12.500 mW  absorbed
  R3              12.500 mW  absorbed
  Net               0.000 W  (should be 0)
=============================
```

If a circuit cannot be solved (a floating node, or two voltage sources fighting
each other), option 5 prints an error instead of crashing.

---

## Project Structure


```
circuit_solver_2140/
├── include/              # header files
│   ├── tasks.h           # task1() to task7(), one per menu option
│   ├── circuit.h         # Component and Circuit classes
│   ├── parser.h          # Parser class (file and terminal input)
│   ├── validate.h        # Validator class
│   ├── solver.h          # Solver class (nodal analysis, currents, power)
│   └── output.h          # Output class (results display)
├── src/                  # source files
│   ├── main.cpp          # menu and switch
│   ├── tasks.cpp
│   ├── circuit.cpp
│   ├── parser.cpp
│   ├── validate.cpp
│   ├── solver.cpp
│   └── output.cpp
├── tests/                # example circuit and test netlists with expected answers
├── docs/                 # PDF report and Excel project plan
└── README.md
```

---

## Testing

The solver is validated against at least 10 DC circuits with hand-calculated
answers. The target is matching hand calculations within **0.1%** on every test
circuit, plus correct error messages on a set of invalid inputs.

The test circuits are in `tests/`. Their hand-worked expected answers are in
`tests/expected_results.md`.

---

## Known Limitations

Out of scope for this project:

- AC, phasor, or time-domain (transient) analysis
- Capacitors, inductors, diodes, transistors, and op-amps
- Dependent (controlled) sources
- Any graphical user interface or schematic editor
- Exporting results to formats other than plain text
- Node numbers must not skip a number (using 0 and 2 but no 1 is treated as unsolvable)

---

## AI Use

AI tools were permitted for this project and were used to generate most of the code from our design, pseudocode, and task descriptions. The team planned the architecture and test cases, reviewed and debugged the generated code, and verified all results against hand calculations.

---

## Repository

GitHub: https://github.com/zhongtia111/circuit_solver_2140
