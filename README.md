# Distributed Matrix Multiplication Using MPI in C

## Assignment Overview

This project demonstrates **parallel matrix multiplication** using the
**Message Passing Interface (MPI)** in the C programming language.

Instead of having one process perform the entire multiplication, the
program divides the work among multiple MPI processes. Each process
calculates a portion of the resulting matrix, and the root process
collects the partial results.

## Objectives

-   Understand the fundamentals of parallel and distributed computing.
-   Learn how MPI processes communicate with one another.
-   Distribute matrix data among multiple processes.
-   Perform matrix multiplication in parallel using C and MPI.
-   Collect and display the final result at the root process.

## How It Works

The example uses two `4 × 4` matrices.

1.  MPI is initialized and each process obtains its rank and the total
    number of processes.
2.  The root process (rank 0) initializes matrices **A** and **B**.
3.  `MPI_Scatter()` distributes equal-sized groups of rows from matrix A
    to the processes.
4.  `MPI_Bcast()` broadcasts the complete matrix B to every process.
5.  Each process multiplies its assigned rows of A by matrix B and
    calculates its corresponding rows of C.
6.  `MPI_Gather()` collects the partial result rows at the root process.
7.  The root process prints the final matrix C.
8.  `MPI_Finalize()` ends the MPI environment.

For matrices A and B, the result is calculated using:

\[ C\[i\]\[j\] = `\sum`{=tex}\_{k=0}\^{N-1} A\[i\]\[k\]
`\times `{=tex}B\[k\]\[j\] \]

## Technologies Used

-   **Language:** C
-   **Parallel programming:** MPI
-   **MPI implementation:** Open MPI
-   **Compiler:** `mpicc`
-   **Operating system:** Linux (Ubuntu, Linux Mint, or another
    MPI-compatible system)

## MPI Functions Used

  -----------------------------------------------------------------------
  MPI function                        Purpose
  ----------------------------------- -----------------------------------
  `MPI_Init()`                        Initializes the MPI execution
                                      environment.

  `MPI_Comm_rank()`                   Returns the rank (ID) of the
                                      current process.

  `MPI_Comm_size()`                   Returns the total number of
                                      processes.

  `MPI_Scatter()`                     Distributes portions of matrix A
                                      from the root process.

  `MPI_Bcast()`                       Broadcasts matrix B to all
                                      processes.

  `MPI_Gather()`                      Collects the partial result
                                      matrices at the root process.

  `MPI_Finalize()`                    Terminates the MPI execution
                                      environment.
  -----------------------------------------------------------------------

## Requirements

On Ubuntu or Linux Mint, install Open MPI and its development files:

``` bash
sudo apt update
sudo apt install openmpi-bin libopenmpi-dev
```


## Compile and Run

Save the C source code as `matrix.c`.

Compile it with:

``` bash
mpicc matrix.c -o matrix
```

Run it with four MPI processes:

``` bash
mpirun -np 4 ./matrix
```

You can also run the program with two processes:

``` bash
mpirun -np 2 ./matrix
```


## Sample Input Matrices

The program initializes both matrices as follows:

**Matrix A**

``` text
 1   2   3   4
 5   6   7   8
 9  10  11  12
13  14  15  16
```

**Matrix B**

``` text
 1   2   3   4
 5   6   7   8
 9  10  11  12
13  14  15  16
```

## Expected Output

``` text
Resultant Matrix C:

90      100     110     120
202     228     254     280
314     356     398     440
426     484     542     600
```

## Process Distribution

When the program runs with four processes, the rows are distributed as
follows:

  Process       Rows received from A   Rows calculated in C
  ----------- ---------------------- ----------------------
  P0 (root)                        1                      1
  P1                               2                      2
  P2                               3                      3
  P3                               4                      4

Each process computes its assigned result rows independently. The root
process gathers those rows in their original order.

## Project Structure

``` text
distributed-matrix-multiplication/
├── matrix.c
└── README.md
```

## Learning Outcome

This assignment illustrates how a computational problem can be divided
among multiple processes using MPI. It provides practical experience
with process identification, data distribution, broadcasting, parallel
computation, and result collection.


