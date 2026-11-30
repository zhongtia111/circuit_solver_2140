# Iteration 4 report: fill-ins for Tianhong Zhong

## Table 2 (Final Task Table)
T1, T2, T3 Status: **Done** (remove the red)

## Table 3 (Classes), Parser row
Public Methods: loadFromFile(), readFromTerminal(), parseLine(), getLastError()

## Section 3.5 (Changes Since Iteration 3), add a bullet
- The parser (T1, T2) is finished, and options 1-3 now work. A file with any bad line is
  refused, and every bad line is listed by line number. In terminal input, a bad line is
  skipped so it can be typed again. In both cases the circuit that was loaded before stays
  unchanged. Loading a new circuit clears old results. Parser gained getLastError() so the
  task functions can print why a load failed.

## Section 4 (Implementation), add after the solver paragraph
The parser reads one component per line in the form "Name NodeA NodeB Value". parseLine()
removes anything after a #, skips blank lines, and splits the rest into four fields. The nodes
must be whole numbers and the value must be a number (1000, 0.002, and 1e3 all work).
Otherwise the line is rejected with a message such as 'R1: node "abc" is not a whole number'.
The first letter of the name sets the type. An unknown letter is still loaded so that
validation (T4) can report it. loadFromFile() reads into a new Circuit and replaces the
current one only if every line parsed, so a bad file never leaves a half-loaded circuit.
Files saved on Windows (\r\n line endings) load correctly.

## Table 6 (Test Table)
| ID | Actual | P/F |
|---|---|---|
| TC18 | Loaded 4 component(s); option 3 lists V1, R1, R2, R3, same as option 7 | Pass |
| TC19 | Error: could not open file "tests/nope.txt". The current circuit was not changed. | Pass |
| TC20 | Loaded 2 component(s); option 3 lists V1 1 0 10, R1 1 0 1000 | Pass |
| TC21 | Skipped: R1: node "abc" is not a whole number. Type the line again. | Pass |

(TC22-TC24 belong to Jayden. When run, they gave: TC22 all 4 components listed; TC23
"No circuit loaded."; TC24 with tests/circuit07.txt: valid, solved, V = 10/4/2 V, matches
expected_results.md.)

## Table 7 (Bugs), row 2
| Bug | Problem | Fix | Status |
|---|---|---|---|
| 2 | While testing the parser with piped input, the menu looped forever printing "Please enter a number." when input ended (Ctrl-D or end of a script), because main.cpp clears the error and tries again even at end of input. | main.cpp now checks cin.eof() before the error check and ends the program with "Goodbye!" when input ends. | Fixed |

## Section 6: Sample Program Output

**Option 1: Load netlist from file**
```
Enter choice: 1
Enter netlist file name (for example tests/example.txt): tests/example.txt
Loaded 4 component(s) from tests/example.txt.

Enter choice: 1
Enter netlist file name (for example tests/example.txt): tests/invalid07_bad_value.txt
  Line 2: R1: value "abc" is not a number
Error: 1 bad line(s) in "tests/invalid07_bad_value.txt". The current circuit was not changed.
```

**Option 2: Enter netlist from terminal**
```
Enter choice: 2
Type one component per line as: Name NodeA NodeB Value  (node 0 is ground)
Press Enter on an empty line or type "end" when finished.
> V1 1 0 10
> R1 1 abc 100
  Skipped: R1: node "abc" is not a whole number. Type the line again.
> R1 1 0 1000
>
Loaded 2 component(s) from the terminal.
```

**Option 3: Display current circuit**
```
Enter choice: 3
Circuit with 4 component(s) and 2 node(s) besides ground:
  V1 1 0 10
  R1 1 2 1000
  R2 2 0 2000
  R3 2 0 2000
```

## Table 8 (Contributions), Tianhong row
- **Implemented:** Parser class (T1, T2). parseLine() reads "Name NodeA NodeB Value" lines,
  skips blank lines and # comments, and rejects lines with missing fields or non-numeric nodes
  or values. loadFromFile() lists every bad line by line number and keeps the old circuit if
  anything is wrong. readFromTerminal() skips a bad line so it can be typed again. Connected
  options 1-3 (task1() to task3()).
- **Tested:** Ran TC18-TC21. Cross-tested Jayden's validation on circuits loaded from files
  (invalid06 unknown type, invalid09 empty), and checked that invalid07 (value "abc") is
  rejected by the parser.
