# Test Circuits and Expected Results

Hand-solved answers for the test netlists in `tests/`. The solver passes a test when every value matches within 0.1%.

## Conventions

- Netlist line format: `Name Node+ Node- Value`. Node `0` is ground. Values are in ohms, volts and amps.
- Voltage source: `Node+` is the positive terminal.
- Current source: pushes `Value` amps **into** `Node+` (and out of `Node-`).
- Branch current $I$ is measured from `Node+` to `Node-` through the component.
- Power is absorbed power, $P = (v_{+} - v_{-})\,I$. A negative value means the component delivers power. The net power of every circuit is $0$.
- Node voltages are written $v_1, v_2, \dots$ so they are not confused with source names $V1, V2$.

---

## Circuit 02 — Single resistor (`circuit02.txt`)

```
V1 1 0 12
R1 1 0 4000
```

The source sets $v_1 = V1 = 12\text{ V}$. Ohm's law across R1:

$$I_{R1} = \frac{v_1 - 0}{R_1}$$

Plug in numbers:

$$I_{R1} = \frac{12}{4000} = 0.003\text{ A} = 3\text{ mA}$$

$$P_{R1} = v_1 I_{R1} = (12)(0.003) = 0.036\text{ W} = 36\text{ mW}$$

The same current leaves V1 through its positive terminal, so $I_{V1} = -3\text{ mA}$ and $P_{V1} = (12)(-0.003) = -36\text{ mW}$.

| Item | Value |
|---|---|
| $v_1$ | 12 V |
| R1 | 3 mA, 36 mW |
| V1 | −3 mA, −36 mW |

---

## Circuit 03 — Voltage divider (`circuit03.txt`)

```
V1 1 0 9
R1 1 2 2000
R2 2 0 1000
```

$v_1 = 9\text{ V}$. KCL at node 2 (currents leaving the node add to zero):

$$\frac{v_2 - v_1}{R_1} + \frac{v_2}{R_2} = 0$$

Multiply both sides by $R_1 R_2$:

$$R_2(v_2 - v_1) + R_1 v_2 = 0$$

Expand:

$$R_2 v_2 - R_2 v_1 + R_1 v_2 = 0$$

Move $R_2 v_1$ to the right side and factor out $v_2$:

$$v_2(R_1 + R_2) = R_2 v_1$$

Divide both sides by $(R_1 + R_2)$:

$$v_2 = \frac{R_2 v_1}{R_1 + R_2}$$

Plug in numbers:

$$v_2 = \frac{(1000)(9)}{2000 + 1000} = \frac{9000}{3000} = 3\text{ V}$$

Currents (R1 and R2 are in series, so they carry the same current):

$$I_{R1} = \frac{v_1 - v_2}{R_1} = \frac{9 - 3}{2000} = 0.003\text{ A}, \qquad I_{R2} = \frac{v_2}{R_2} = \frac{3}{1000} = 0.003\text{ A}$$

Power:

$$P_{R1} = (6)(0.003) = 18\text{ mW}, \quad P_{R2} = (3)(0.003) = 9\text{ mW}, \quad P_{V1} = (9)(-0.003) = -27\text{ mW}$$

| Item | Value |
|---|---|
| $v_1$, $v_2$ | 9 V, 3 V |
| R1 | 3 mA, 18 mW |
| R2 | 3 mA, 9 mW |
| V1 | −3 mA, −27 mW |

---

## Circuit 04 — Three resistors in series (`circuit04.txt`)

```
V1 1 0 12
R1 1 2 1000
R2 2 3 2000
R3 3 0 3000
```

KVL around the loop:

$$V1 = I R_1 + I R_2 + I R_3 = I(R_1 + R_2 + R_3)$$

Divide both sides by $(R_1 + R_2 + R_3)$:

$$I = \frac{V1}{R_1 + R_2 + R_3}$$

Node voltages are the drops below each node:

$$v_3 = I R_3, \qquad v_2 = I(R_2 + R_3)$$

Plug in numbers:

$$I = \frac{12}{1000 + 2000 + 3000} = \frac{12}{6000} = 0.002\text{ A} = 2\text{ mA}$$

$$v_3 = (0.002)(3000) = 6\text{ V}, \qquad v_2 = (0.002)(2000 + 3000) = 10\text{ V}$$

Power, using $P = I^2 R$:

$$P_{R1} = (0.002)^2(1000) = 4\text{ mW}, \quad P_{R2} = (0.002)^2(2000) = 8\text{ mW}, \quad P_{R3} = (0.002)^2(3000) = 12\text{ mW}$$

$$P_{V1} = (12)(-0.002) = -24\text{ mW}$$

| Item | Value |
|---|---|
| $v_1$, $v_2$, $v_3$ | 12 V, 10 V, 6 V |
| R1 | 2 mA, 4 mW |
| R2 | 2 mA, 8 mW |
| R3 | 2 mA, 12 mW |
| V1 | −2 mA, −24 mW |

---

## Circuit 05 — Current source into two parallel resistors (`circuit05.txt`)

```
I1 1 0 0.01
R1 1 0 1000
R2 1 0 1000
```

KCL at node 1 (current in from I1 equals current out through R1 and R2):

$$I_s = \frac{v_1}{R_1} + \frac{v_1}{R_2}$$

Multiply both sides by $R_1 R_2$:

$$I_s R_1 R_2 = v_1 R_2 + v_1 R_1 = v_1(R_1 + R_2)$$

Divide both sides by $(R_1 + R_2)$:

$$v_1 = \frac{I_s R_1 R_2}{R_1 + R_2}$$

Plug in numbers:

$$v_1 = \frac{(0.01)(1000)(1000)}{1000 + 1000} = \frac{10000}{2000} = 5\text{ V}$$

$$I_{R1} = I_{R2} = \frac{5}{1000} = 0.005\text{ A} = 5\text{ mA}$$

$$P_{R1} = P_{R2} = (5)(0.005) = 25\text{ mW}$$

I1 pushes current into node 1, so the current from `Node+` to `Node-` through it is $-10\text{ mA}$, and $P_{I1} = (5)(-0.01) = -50\text{ mW}$.

| Item | Value |
|---|---|
| $v_1$ | 5 V |
| R1 | 5 mA, 25 mW |
| R2 | 5 mA, 25 mW |
| I1 | −10 mA, −50 mW |

---

## Circuit 06 — Current source into series resistors (`circuit06.txt`)

```
I1 1 0 0.002
R1 1 2 1000
R2 2 0 2000
```

All of $I_s$ must flow through R1 and then R2 (there is no other path), so:

$$I_{R1} = I_{R2} = I_s$$

$$v_2 = I_s R_2, \qquad v_1 = v_2 + I_s R_1 = I_s(R_1 + R_2)$$

Plug in numbers:

$$v_2 = (0.002)(2000) = 4\text{ V}, \qquad v_1 = (0.002)(1000 + 2000) = 6\text{ V}$$

$$P_{R1} = (0.002)^2(1000) = 4\text{ mW}, \quad P_{R2} = (0.002)^2(2000) = 8\text{ mW}, \quad P_{I1} = (6)(-0.002) = -12\text{ mW}$$

| Item | Value |
|---|---|
| $v_1$, $v_2$ | 6 V, 4 V |
| R1 | 2 mA, 4 mW |
| R2 | 2 mA, 8 mW |
| I1 | −2 mA, −12 mW |

---

## Circuit 07 — Two voltage sources (`circuit07.txt`)

```
V1 1 0 10
V2 3 0 2
R1 1 2 1000
R2 2 3 1000
R3 2 0 1000
```

The sources set $v_1 = 10\text{ V}$ and $v_3 = 2\text{ V}$. KCL at node 2:

$$\frac{v_2 - v_1}{R} + \frac{v_2 - v_3}{R} + \frac{v_2}{R} = 0 \qquad (R_1 = R_2 = R_3 = R)$$

Multiply both sides by $R$:

$$(v_2 - v_1) + (v_2 - v_3) + v_2 = 0$$

Collect the $v_2$ terms:

$$3v_2 - v_1 - v_3 = 0$$

Add $v_1 + v_3$ to both sides, then divide by 3:

$$v_2 = \frac{v_1 + v_3}{3}$$

Plug in numbers:

$$v_2 = \frac{10 + 2}{3} = 4\text{ V}$$

Currents:

$$I_{R1} = \frac{10 - 4}{1000} = 6\text{ mA}, \quad I_{R2} = \frac{4 - 2}{1000} = 2\text{ mA}, \quad I_{R3} = \frac{4}{1000} = 4\text{ mA}$$

V1 supplies the 6 mA that leaves node 1 through R1, so $I_{V1} = -6\text{ mA}$. The 2 mA in R2 flows into node 3 and enters V2 at its positive terminal, so $I_{V2} = +2\text{ mA}$ and **V2 absorbs power**.

$$P_{R1} = (6)(0.006) = 36\text{ mW}, \quad P_{R2} = (2)(0.002) = 4\text{ mW}, \quad P_{R3} = (4)(0.004) = 16\text{ mW}$$

$$P_{V1} = (10)(-0.006) = -60\text{ mW}, \quad P_{V2} = (2)(0.002) = 4\text{ mW}$$

| Item | Value |
|---|---|
| $v_1$, $v_2$, $v_3$ | 10 V, 4 V, 2 V |
| R1 | 6 mA, 36 mW |
| R2 | 2 mA, 4 mW |
| R3 | 4 mA, 16 mW |
| V1 | −6 mA, −60 mW |
| V2 | 2 mA, 4 mW (absorbing) |

---

## Circuit 08 — Voltage source and current source (`circuit08.txt`)

```
V1 1 0 10
R1 1 2 2000
R2 2 0 2000
I1 2 0 0.001
```

$v_1 = 10\text{ V}$. KCL at node 2 (I1 pushes $I_s$ into node 2):

$$\frac{v_2 - v_1}{R_1} + \frac{v_2}{R_2} - I_s = 0$$

Multiply both sides by $R_1 R_2$:

$$R_2(v_2 - v_1) + R_1 v_2 - I_s R_1 R_2 = 0$$

Expand and move the terms without $v_2$ to the right side:

$$R_2 v_2 + R_1 v_2 = R_2 v_1 + I_s R_1 R_2$$

Factor out $v_2$ and divide by $(R_1 + R_2)$:

$$v_2 = \frac{R_2 v_1 + I_s R_1 R_2}{R_1 + R_2}$$

Plug in numbers:

$$v_2 = \frac{(2000)(10) + (0.001)(2000)(2000)}{2000 + 2000} = \frac{20000 + 4000}{4000} = 6\text{ V}$$

Currents:

$$I_{R1} = \frac{10 - 6}{2000} = 2\text{ mA}, \qquad I_{R2} = \frac{6}{2000} = 3\text{ mA}$$

$$P_{R1} = (4)(0.002) = 8\text{ mW}, \quad P_{R2} = (6)(0.003) = 18\text{ mW}$$

$$P_{V1} = (10)(-0.002) = -20\text{ mW}, \quad P_{I1} = (6)(-0.001) = -6\text{ mW}$$

| Item | Value |
|---|---|
| $v_1$, $v_2$ | 10 V, 6 V |
| R1 | 2 mA, 8 mW |
| R2 | 3 mA, 18 mW |
| V1 | −2 mA, −20 mW |
| I1 | −1 mA, −6 mW |

---

## Circuit 09 — Unbalanced Wheatstone bridge (`circuit09.txt`)

```
V1 1 0 10
R1 1 2 1000
R2 1 3 2000
R3 2 0 2000
R4 3 0 1000
R5 2 3 1000
```

$v_1 = 10\text{ V}$. Two unknowns, $v_2$ and $v_3$. KCL at node 2:

$$\frac{v_2 - v_1}{R_1} + \frac{v_2}{R_3} + \frac{v_2 - v_3}{R_5} = 0$$

KCL at node 3:

$$\frac{v_3 - v_1}{R_2} + \frac{v_3}{R_4} + \frac{v_3 - v_2}{R_5} = 0$$

Plug in resistances in kΩ ($R_1 = 1$, $R_2 = 2$, $R_3 = 2$, $R_4 = 1$, $R_5 = 1$) and $v_1 = 10$. Node 2:

$$\frac{v_2 - 10}{1} + \frac{v_2}{2} + \frac{v_2 - v_3}{1} = 0$$

Multiply both sides by 2:

$$2v_2 - 20 + v_2 + 2v_2 - 2v_3 = 0$$

$$5v_2 - 2v_3 = 20 \qquad \text{(A)}$$

Node 3:

$$\frac{v_3 - 10}{2} + \frac{v_3}{1} + \frac{v_3 - v_2}{1} = 0$$

Multiply both sides by 2:

$$v_3 - 10 + 2v_3 + 2v_3 - 2v_2 = 0$$

$$-2v_2 + 5v_3 = 10 \qquad \text{(B)}$$

Solve (A) for $v_2$:

$$v_2 = \frac{20 + 2v_3}{5}$$

Substitute into (B):

$$-2\left(\frac{20 + 2v_3}{5}\right) + 5v_3 = 10$$

Multiply both sides by 5:

$$-40 - 4v_3 + 25v_3 = 50$$

$$21v_3 = 90 \quad\Rightarrow\quad v_3 = \frac{30}{7} \approx 4.2857\text{ V}$$

Back into the expression for $v_2$:

$$v_2 = \frac{20 + 2\left(\frac{30}{7}\right)}{5} = \frac{\frac{140}{7} + \frac{60}{7}}{5} = \frac{200/7}{5} = \frac{40}{7} \approx 5.7143\text{ V}$$

Currents (kΩ and V give mA):

$$I_{R1} = \frac{10 - \frac{40}{7}}{1} = \frac{30}{7} \approx 4.2857\text{ mA}, \qquad I_{R2} = \frac{10 - \frac{30}{7}}{2} = \frac{20}{7} \approx 2.8571\text{ mA}$$

$$I_{R3} = \frac{40/7}{2} = \frac{20}{7} \approx 2.8571\text{ mA}, \qquad I_{R4} = \frac{30/7}{1} = \frac{30}{7} \approx 4.2857\text{ mA}$$

$$I_{R5} = \frac{\frac{40}{7} - \frac{30}{7}}{1} = \frac{10}{7} \approx 1.4286\text{ mA}$$

$$I_{V1} = -(I_{R1} + I_{R2}) = -\frac{50}{7} \approx -7.1429\text{ mA}$$

Power, $P = I^2 R$ (mA² × kΩ gives mW):

$$P_{R1} = \left(\tfrac{30}{7}\right)^2(1) = \tfrac{900}{49} \approx 18.367\text{ mW}, \qquad P_{R2} = \left(\tfrac{20}{7}\right)^2(2) = \tfrac{800}{49} \approx 16.327\text{ mW}$$

$$P_{R3} = \left(\tfrac{20}{7}\right)^2(2) = \tfrac{800}{49} \approx 16.327\text{ mW}, \qquad P_{R4} = \left(\tfrac{30}{7}\right)^2(1) = \tfrac{900}{49} \approx 18.367\text{ mW}$$

$$P_{R5} = \left(\tfrac{10}{7}\right)^2(1) = \tfrac{100}{49} \approx 2.041\text{ mW}, \qquad P_{V1} = (10)\left(-\tfrac{50}{7}\right) = -\tfrac{500}{7} \approx -71.429\text{ mW}$$

| Item | Value |
|---|---|
| $v_1$, $v_2$, $v_3$ | 10 V, 5.7143 V, 4.2857 V |
| R1 | 4.2857 mA, 18.367 mW |
| R2 | 2.8571 mA, 16.327 mW |
| R3 | 2.8571 mA, 16.327 mW |
| R4 | 4.2857 mA, 18.367 mW |
| R5 | 1.4286 mA, 2.041 mW |
| V1 | −7.1429 mA, −71.429 mW |

---

## Circuit 10 — Resistor ladder (`circuit10.txt`)

```
V1 1 0 24
R1 1 2 2000
R2 2 0 4000
R3 2 3 2000
R4 3 0 2000
```

R3 and R4 are in series:

$$R_{34} = R_3 + R_4$$

That combination is in parallel with R2:

$$R_{p} = \frac{R_2 R_{34}}{R_2 + R_{34}}$$

R1 is in series with that, so the source current is:

$$I = \frac{V1}{R_1 + R_p}$$

Then $v_2 = I R_p$, and $v_3$ comes from the divider R3–R4:

$$v_3 = \frac{R_4}{R_3 + R_4}\, v_2$$

Plug in numbers:

$$R_{34} = 2000 + 2000 = 4000\ \Omega, \qquad R_p = \frac{(4000)(4000)}{4000 + 4000} = 2000\ \Omega$$

$$I = \frac{24}{2000 + 2000} = 0.006\text{ A} = 6\text{ mA}$$

$$v_2 = (0.006)(2000) = 12\text{ V}, \qquad v_3 = \frac{2000}{4000}(12) = 6\text{ V}$$

Currents:

$$I_{R1} = 6\text{ mA}, \quad I_{R2} = \frac{12}{4000} = 3\text{ mA}, \quad I_{R3} = I_{R4} = \frac{6}{2000} = 3\text{ mA}$$

Power:

$$P_{R1} = (12)(0.006) = 72\text{ mW}, \quad P_{R2} = (12)(0.003) = 36\text{ mW}, \quad P_{R3} = P_{R4} = (6)(0.003) = 18\text{ mW}$$

$$P_{V1} = (24)(-0.006) = -144\text{ mW}$$

| Item | Value |
|---|---|
| $v_1$, $v_2$, $v_3$ | 24 V, 12 V, 6 V |
| R1 | 6 mA, 72 mW |
| R2 | 3 mA, 36 mW |
| R3 | 3 mA, 18 mW |
| R4 | 3 mA, 18 mW |
| V1 | −6 mA, −144 mW |

---

## Invalid Netlists (validation and error handling)

These files must produce an error message and return to the menu without crashing.

| File | Problem | Expected behavior | Caught by |
|---|---|---|---|
| `invalid01_no_ground.txt` | No component touches node 0 | Error: missing ground node | Validation (T4) |
| `invalid02_negative_resistor.txt` | R1 = −1000 Ω | Error: resistance must be positive | Validation (T4) |
| `invalid03_zero_resistor.txt` | R1 = 0 Ω | Error: resistance must be positive | Validation (T4) |
| `invalid04_duplicate_name.txt` | Two components named R1 | Error: duplicate component name | Validation (T4) |
| `invalid05_same_node.txt` | R2 connects node 2 to node 2 | Error: component connected to the same node twice | Validation (T4) |
| `invalid06_unknown_type.txt` | `X1` is not R, V or I | Error: unknown component type | Parser (T1) or Validation (T4) |
| `invalid07_bad_value.txt` | Value `abc` is not a number | Error: invalid value, no crash | Parser (T1) |
| `invalid08_conflicting_sources.txt` | 5 V and 10 V sources across the same nodes | Error: circuit cannot be solved (singular matrix) | Solver (T5) |
| `invalid09_empty.txt` | Empty file | Error: circuit is empty | Validation (T4) |
