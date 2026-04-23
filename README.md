# CPU Simulator in C++

A simple CPU simulator written in C++ that executes instructions from a text file and mimics basic processor behavior.

## Features

- 16-bit saturated registers
- Multiple registers (`a`, `b`, `c`, `d`)
- Memory simulation (read/write)
- Stack implementation (`push` / `pop`)
- Instruction parsing and execution

## Examples

### Example 1
```text
SET a 5
ADD a 6
PRINT a
```

---

### Example 2
```text
SET 5
ADD 6
PRINT
SUB 4
IFNZ
PRINT
SUB 10
IFNZ
PRINT
```

**Output**
```text
11
7
```

---

### Example 3
```text
SET a 150
SET b 130
PUSH a
ADD a b
PUSH a
STORE 100 a
STORE 101 b
POP c
PRINT c
POP d
PRINT d
LOAD 100 b
IFNZ b
PRINT b
LOAD 101 a
PRINT a
SUB b b
IFNZ b
PRINT b
```

**Output**
```text
280
150
256
130
```

_or depending on implementation:_
```text
280
150
33304
130
```

## Project Structure

```
cpu-simulator/
├── src/
│   ├── main.cpp
│   ├── instruction.cpp
│   ├── memory.cpp
│   └── register.cpp
├── include/
│   ├── instruction.hpp
│   ├── memory.hpp
│   └── register.hpp
├── programs/
│   ├── example1.txt
│   ├── example2.txt
│   └── example3.txt
├── README.md
└── Makefile
```

## Build & Run

Compile the project:

```bash
make
```

Run the simulator with a program file:

```bash
./exec programs/example1.txt
```

You can also try the other examples:

```bash
./exec programs/example2.txt
./exec programs/example3.txt
```

Or using Makefile shortcuts:

```bash
make run
make run2
make run3
```

## Notes

- The simulator uses **16-bit saturated arithmetic**
- Program behavior may vary slightly depending on implementation choices
- Input programs are simple text files containing instructions
