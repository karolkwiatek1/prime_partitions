# Prime Integer Partition Generator

## Description

This project provides a C++ implementation for generating specific partitions of an integer $n$. A partition of $n$ is a representation of this number as a sum of positive integers: $n = n_1 + n_2 + \dots + n_r$ such that $n_1 \ge n_2 \ge \dots \ge n_r$.

This tool specifically finds partitions where:

* All parts $n_i$ are **prime numbers**.
* The largest part $n_1$ is **exactly equal to** a given value $k$.

The program sorts partitions starting from the "smallest" one, based on the frequency of their parts (upper indices representation).

## Problem Specification

The input $n$ is expected to fit within a single byte (0-255).

### Input Format

1. The first line contains an integer representing the number of test cases.
2. Each following line contains two space-separated integers: `n` (the number to partition) and `k` (the required largest prime part).

### Output Format

* Valid partitions are printed with parts separated by the `+` symbol.
* If no partition exists for a given pair of `n` and `k`, the program produces no output for that specific case.

## Example

### Input

```text
3
12 5
5 2
27 17
```

### Output

```text
5+3+2+2
5+5+2
17+2+2+2+2+2
17+3+3+2+2
17+5+3+2
17+5+5
17+7+3
```

## Getting Started

### Prerequisites

* A C++ compiler (eg. `g++`, `clang++`, or MSVC).
* Standard C++11 library or higher.

### Compilation

To compile the program using `g++`, run the following command in your terminal:

```Bash
g++ -O3 main.cpp -o partition_gen
```

### Running the program

You can run the executable and provide input manually or via a file:

```Bash
./partition_gen < input.txt
```

## Implementation details

* **Language:** C++
* **Algorithm:** Recursive backtracking with constraints on primality and maximum part size.
* **Memory Efficiency:** Optimized for *n* within the byte range. 