# CC373: Operating Systems — Lab 6 (CPU Scheduling Policies)

A C++ implementation and visualizer for CPU scheduling algorithms, supporting both timeline tracing (`trace`) and performance statistics (`stats`).

## Implemented Scheduling Policies

| ID | Policy | Description |
| :--- | :--- | :--- |
| `1` | **FCFS** | First Come First Serve (Non-preemptive) |
| `2-q` | **RR** | Round Robin with time quantum `q` (e.g., `2-4`) |
| `3` | **SPN** | Shortest Process Next (Non-preemptive) |
| `4` | **SRT** | Shortest Remaining Time (Preemptive) |
| `5` | **HRRN** | Highest Response Ratio Next (Non-preemptive) |
| `6` | **FB-1** | Multilevel Feedback Queue with `q = 1` at all levels |
| `7` | **FB-2i** | Multilevel Feedback Queue with `q = 2^i` at level `i` |
| `8-q` | **Aging** | Xinu-style priority scheduling with aging and quantum `q` (e.g., `8-1`) |

## Project Files

- `main1.cpp` — Complete source code for all 8 scheduling policies, `trace`, and `stats` output.
- `Makefile` — Builds the `lab6` executable.
- `README.md` — Build and usage instructions.

## Compilation

Make sure `g++` and `make` are installed, then run inside the project directory:

```bash
make
```

This produces the executable binary `lab6` in the same directory.

To remove the compiled binary:

```bash
make clean
```

## Usage

The program reads from `stdin` and writes to `stdout`. Run it using input redirection or piping:

```bash
./lab6 < 01a-input.txt
```

or:

```bash
cat 01a-input.txt | ./lab6
```

### Verifying Against Test Cases

To compare your output against an expected output file using `diff` (no output means an exact match):

```bash
cat 01a-input.txt | ./lab6 | diff 01a-output.txt -
```

To run all test cases in a `testcases/` directory at once:

```bash
for f in testcases/*-input.txt; do
    base=$(basename "$f" -input.txt)
    ./lab6 < "$f" | diff -u "testcases/${base}-output.txt" - || echo "FAILED: $base"
done
```

## Input Format

1. **Line 1:** Output mode (`trace` or `stats`).
2. **Line 2:** Comma-separated list of policies (e.g., `1,2-4,3,5,8-1`).
3. **Line 3:** Last time instant of the simulation (`last`).
4. **Line 4:** Number of processes (`n`).
5. **Next `n` lines:** `<Name>,<ArrivalTime>,<ServiceTime>` for policies `1–7`, or `<Name>,<ArrivalTime>,<InitialPriority>` for policy `8`.
