# Lab 6

## Files

This folder contains:

- `Makefile`
- `README.md`
- `main1.cpp` (the source code)

## How to compile
```
make

```

The Makefile runs this line, which creates the program `lab6` in the same folder:
```
g++ -o lab6 main1.cpp

```

## How to run

The program reads the input from stdin and writes the output to stdout.



Using input redirection:
```
./lab6 < 01a-input.txt

```

Using a pipe (the output of `cat` is sent as input to `lab6`):
```
cat 01a-input.txt | ./lab6

```

## How to check the output

Pipe the output of `lab6` into `diff` to compare it with the expected output:
```
cat 01a-input.txt | ./lab6 | diff 01a-output.txt -
cat 01b-input.txt | ./lab6 | diff 01b-output.txt -

```

If `diff` prints nothing, the output is exactly the same as the expected output.

## Modes

The program has 2 modes (the first line of the input):

- `trace`
- `stats`

## Algorithms

The program has 8 algorithms:

1. FCFS
2. RR
3. SPN
4. SRT
5. HRRN
6. FB-1
7. FB-2i
8. Aging