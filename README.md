# Parallel Computing | Performance Analysis of Square Pyramidal Numbers

A parallel computing project that explores and compares serial and parallel approaches for calculating **Square Pyramidal Numbers** using C/C++, MPI, and OpenMP.

The project implements three computational approaches:

- **Serial Computing:** A sequential implementation that calculates the sum of squares.
- **MPI (Message Passing Interface):** A distributed-memory parallel implementation using multiple processes.
- **OpenMP:** A shared-memory parallel implementation using multiple threads.

The project focuses on understanding parallel processing, workload distribution, execution time, and performance comparison across different computing approaches.

**My Role:** OpenMP Developer

**GitHub Repository:** [Parallel Computing Project](https://github.com/hanan-alharbi-cs/Parallel-Computing-Project)

**Course Project:** CS424 – Parallel Computing

---

## Project Overview

The Square Pyramidal Number is the sum of the squares of the first `n` positive integers:

\[
P(n) = 1^2 + 2^2 + 3^2 + \cdots + n^2
\]

Its mathematical formula is:

\[
P(n) = \frac{n(n+1)(2n+1)}{6}
\]

This project implements the calculation using serial and parallel programming techniques to explore how distributing computational work across processes or threads affects execution time.

The implementations are compared to understand the potential performance benefits and trade-offs of parallel computing.

## Problem Statement

Computing a large sequence of squared integers involves repetitive arithmetic operations.

A sequential implementation performs all calculations using a single execution flow, which can become time-consuming as the input size increases.

Parallel computing provides alternative approaches by distributing calculations across multiple processes or threads.

The main challenge addressed by this project is understanding how different parallel programming models can improve computational performance while maintaining the correctness of the final result.

## Proposed Solution

The project implements three versions of the same calculation:

1. A serial implementation using a sequential loop.
2. An MPI implementation that distributes iterations across multiple processes.
3. An OpenMP implementation that distributes loop iterations across multiple threads.

Each implementation calculates the sum of squares and measures its execution time.

The results can then be used to study execution-time differences and evaluate parallel performance.

---

## Key Features

### 1. Serial Implementation

- Calculates the Square Pyramidal Number using a sequential loop.
- Iterates from `1` to `n`.
- Computes each integer's square.
- Accumulates the squared values into a single result.
- Measures execution time using the C/C++ `clock()` function.

### 2. MPI Parallel Implementation

Uses the Message Passing Interface (MPI) to distribute the calculation across multiple processes.

Key operations include:

- Initializing the MPI environment.
- Identifying each process using its rank.
- Retrieving the total number of processes.
- Broadcasting the input value to all processes.
- Distributing iterations using cyclic data distribution.
- Calculating local partial sums.
- Combining partial sums using `MPI_Reduce`.
- Measuring elapsed time using `MPI_Wtime()`.

Each process calculates a portion of the sequence before the final result is collected by the root process.

### 3. OpenMP Parallel Implementation

Uses OpenMP to parallelize the summation loop across multiple threads.

Key features include:

- User-defined number of threads.
- Parallel loop execution using `#pragma omp parallel for`.
- Reduction operation to safely combine partial sums.
- Static scheduling with chunk size `1`.
- Execution-time measurement using `omp_get_wtime()`.

The OpenMP implementation uses a shared-memory parallel model in which threads work on different loop iterations and combine their partial results.

### 4. Performance Comparison

Compares the execution time of the serial and parallel implementations.

The project explores:

- Sequential execution time.
- MPI execution time with multiple processes.
- OpenMP execution time with multiple threads.
- The effect of different input sizes.
- The relationship between parallel resources and execution time.

### 5. Scalability Analysis

Examines how the computational workload behaves when the number of processes or threads changes.

The comparison helps illustrate the performance characteristics of distributed-memory and shared-memory parallel programming.

---

## Parallel Computing Approaches

### 1. Serial Computing

The serial implementation performs the calculation sequentially.

For every integer from `1` to `n`, it:

1. Calculates the square of the current integer.
2. Adds the squared value to the accumulated result.
3. Continues until all iterations are completed.

The implementation uses a single loop and does not distribute work across multiple execution units.

### 2. MPI – Distributed-Memory Parallelism

The MPI implementation uses multiple processes to calculate partial sums.

It follows these main steps:

1. Initialize the MPI environment using `MPI_Init`.
2. Retrieve the current process rank using `MPI_Comm_rank`.
3. Retrieve the total number of processes using `MPI_Comm_size`.
4. Allow process `0` to read the input value.
5. Broadcast the input using `MPI_Bcast`.
6. Distribute iterations using cyclic distribution.
7. Calculate a local sum in each process.
8. Combine all local sums using `MPI_Reduce`.
9. Display the final result from the root process.
10. Finalize the MPI environment using `MPI_Finalize`.

#### Cyclic Data Distribution

The MPI implementation distributes work using the process rank and total process count.

Each process calculates iterations according to:

```cpp
for (long long i = rank + 1; i <= n; i += size)
```

This assigns different iterations to different processes and allows them to calculate their local partial sums independently.

#### MPI Communication Operations

| MPI Function | Purpose |
|---|---|
| `MPI_Init` | Initializes the MPI environment |
| `MPI_Comm_rank` | Retrieves the process rank |
| `MPI_Comm_size` | Retrieves the number of processes |
| `MPI_Bcast` | Broadcasts the input value |
| `MPI_Reduce` | Combines local sums into a final result |
| `MPI_Wtime` | Measures elapsed wall-clock time |
| `MPI_Finalize` | Terminates the MPI environment |

### 3. OpenMP – Shared-Memory Parallelism

The OpenMP implementation uses multiple threads to execute loop iterations in parallel.

The project uses the following directive:

```cpp
#pragma omp parallel for num_threads(thread_count) \
        reduction(+:result) schedule(static,1)
```

#### OpenMP Implementation Details

| Feature | Description |
|---|---|
| Parallel Directive | `#pragma omp parallel for` |
| Thread Configuration | `num_threads(thread_count)` |
| Reduction | `reduction(+:result)` |
| Scheduling | `schedule(static,1)` |
| Timing Function | `omp_get_wtime()` |

The `reduction(+:result)` clause creates private partial results for the participating threads and combines them into the final result.

The static scheduling policy distributes loop iterations in a predetermined manner.

---

## Performance Analysis

The project compares serial and parallel execution using different input sizes and parallel configurations.

The main performance measurements include:

- Execution time.
- Number of MPI processes.
- Number of OpenMP threads.
- Input size.
- Speedup.
- Parallel efficiency.

### 1. Execution Time

Execution time represents the time required to complete the calculation.

The project uses:

| Implementation | Timing Function |
|---|---|
| Serial | `clock()` |
| MPI | `MPI_Wtime()` |
| OpenMP | `omp_get_wtime()` |

**Note:** These timing functions use different timing models. For a rigorous direct comparison, the timing methodology should be made consistent across implementations.

### 2. Speedup

Speedup measures how much faster a parallel implementation runs compared with the serial implementation.

\[
Speedup = \frac{T_{serial}}{T_{parallel}}
\]

Where:

- \(T_{serial}\) is the serial execution time.
- \(T_{parallel}\) is the parallel execution time.

### 3. Parallel Efficiency

Parallel efficiency measures how effectively the available processes or threads are utilized.

\[
Efficiency = \frac{Speedup}{P}
\]

Where:

- `Speedup` is the measured performance improvement.
- `P` is the number of processes or threads used.

Efficiency can also be expressed as a percentage:

\[
Efficiency(\%) = \frac{Speedup}{P} \times 100
\]

### 4. Input Size and Parallel Resources

The experiments use different input sizes to examine the behavior of each implementation.

The project includes execution outputs for several input sizes, including:

- 100,000
- 500,000
- 1,000,000
- 10,000,000
- 50,000,000
- 100,000,000

Parallel configurations also explore different process or thread counts, including 4, 8, and 16 workers in the performance comparisons.

Actual execution times depend on the hardware, compiler, MPI environment, number of workers, and system load.

No fixed speedup or efficiency values are assumed in this README.

---

## Application & Execution Screenshots

The repository contains screenshots and console outputs from the serial, MPI, and OpenMP implementations.

### 1. Serial Execution

The following screenshots show serial execution outputs for different input sizes.

![Serial Execution - 10 Million](Parallel-Computing-Project/Serial-Code/Serial_New/n%3D10000000.png)

![Serial Execution - 50 Million](Parallel-Computing-Project/Serial-Code/Serial_New/n%3D50000000.png)

![Serial Execution - 100 Million](Parallel-Computing-Project/Serial-Code/Serial_New/n%3D100000000.png)

### 2. MPI Parallel Execution

The following screenshots show MPI console outputs and parallel execution results.

![MPI Parallel Execution](Parallel-Computing-Project/MPI-Code/MPI-Parallel/All-in-command.png)

![MPI Execution - 100000](Parallel-Computing-Project/MPI-Code/MPI-Parallel/Console-100000.png)

![MPI Execution - 500000](Parallel-Computing-Project/MPI-Code/MPI-Parallel/Console-500000.png)

![MPI Execution - 1000000](Parallel-Computing-Project/MPI-Code/MPI-Parallel/Console-1000000.png)

Additional MPI experiment results:

![MPI Test - 100000](Parallel-Computing-Project/MPI-Code/MPI_test/n%3D100%2C000.png)

![MPI Test - 500000](Parallel-Computing-Project/MPI-Code/MPI_test/n%3D500%2C000.png)

![MPI Test - 1000000](Parallel-Computing-Project/MPI-Code/MPI_test/n%3D1%2C000%2C000.png)

### 3. OpenMP Parallel Execution

The repository also contains OpenMP screenshots documenting the implementation and test runs.

![OpenMP Screenshot 258](Parallel-Computing-Project/OpenMP-Code/OpenMP-Test-New/Screenshot%20(258).png)

![OpenMP Screenshot 259](Parallel-Computing-Project/OpenMP-Code/OpenMP-Test-New/Screenshot%20(259).png)

![OpenMP Screenshot 260](Parallel-Computing-Project/OpenMP-Code/OpenMP-Test-New/Screenshot%20(260).png)

![OpenMP Screenshot 261](Parallel-Computing-Project/OpenMP-Code/OpenMP-Test-New/Screenshot%20(261).png)

![OpenMP Screenshot 262](Parallel-Computing-Project/OpenMP-Code/OpenMP-Test-New/Screenshot%20(262).png)

![OpenMP Screenshot 263](Parallel-Computing-Project/OpenMP-Code/OpenMP-Test-New/Screenshot%20(263).png)

![OpenMP Screenshot 264](Parallel-Computing-Project/OpenMP-Code/OpenMP-Test-New/Screenshot%20(264).png)

![OpenMP Screenshot 265](Parallel-Computing-Project/OpenMP-Code/OpenMP-Test-New/Screenshot%20(265).png)

![OpenMP Screenshot 266](Parallel-Computing-Project/OpenMP-Code/OpenMP-Test-New/Screenshot%20(266).png)

---

## Technology Stack

| Category | Technologies |
|---|---|
| Programming Languages | C, C++ |
| Parallel Computing | MPI, OpenMP |
| MPI Communication | MPI Broadcast, MPI Reduce |
| OpenMP Features | Parallel For, Reduction, Static Scheduling |
| Timing | `clock()`, `MPI_Wtime()`, `omp_get_wtime()` |
| Development Environment | Visual Studio |
| Version Control | Git, GitHub |

---

## Repository Structure

```text
Parallel-Computing-Project/
│
├── Parallel-Computing-Project/
│   │
│   ├── Serial-Code/
│   │   └── Serial_New/
│   │       ├── serial.cpp
│   │       ├── n=10000000.png
│   │       ├── n=50000000.png
│   │       └── n=100000000.png
│   │
│   ├── MPI-Code/
│   │   ├── MPI-Parallel/
│   │   │   ├── project.cpp
│   │   │   ├── All-in-command.png
│   │   │   ├── Console-100000.png
│   │   │   ├── Console-500000.png
│   │   │   └── Console-1000000.png
│   │   │
│   │   └── MPI_test/
│   │       ├── MPI_test_tabel.pdf
│   │       ├── n=100,000.png
│   │       ├── n=500,000.png
│   │       └── n=1,000,000.png
│   │
│   ├── OpenMP-Code/
│   │   ├── OpenMP_Project/
│   │   │   ├── OpenMP_Project.cpp
│   │   │   └── OpenMP_Project.vcxproj
│   │   │
│   │   └── OpenMP-Test-New/
│   │       └── OpenMP screenshots
│   │
│   └── Report/
│       └── CS424Project.docx
│
└── README.md
```

---

## Getting Started

The project contains separate C/C++ implementations for serial execution, MPI, and OpenMP.

### Prerequisites

Make sure the following tools are available:

- C/C++ compiler.
- Visual Studio or another compatible C/C++ development environment.
- MPI implementation for the MPI version.
- OpenMP support in the compiler.

### 1. Clone the Repository

```bash
git clone https://github.com/hanan-alharbi-cs/Parallel-Computing-Project.git

cd Parallel-Computing-Project
```

### 2. Run the Serial Implementation

Navigate to the serial source directory:

```text
Parallel-Computing-Project/Serial-Code/Serial_New/
```

Compile the program using a compatible C++ compiler:

```bash
g++ serial.cpp -o serial
```

Run the executable:

```bash
./serial
```

Enter the desired value of `n` when prompted.

### 3. Run the MPI Implementation

Make sure an MPI implementation is installed and available in your environment.

Navigate to:

```text
Parallel-Computing-Project/MPI-Code/MPI-Parallel/
```

Compile using an MPI C++ compiler wrapper:

```bash
mpic++ project.cpp -o mpi_project
```

Run with four processes:

```bash
mpirun -np 4 ./mpi_project
```

On Windows MPI environments, the execution command may be:

```bash
mpiexec -n 4 mpi_project.exe
```

The number of processes can be adjusted according to the experiment.

### 4. Run the OpenMP Implementation

Navigate to:

```text
Parallel-Computing-Project/OpenMP-Code/OpenMP_Project/
```

The project includes a Visual Studio project file:

`OpenMP_Project.vcxproj`

Open the project in Visual Studio, build it, and run the executable.

The program asks for:

1. The input value `n`.
2. The number of threads.

The OpenMP implementation uses the `omp.h` library and requires OpenMP support to be enabled in the compiler.

For GCC-based environments, a compatible compilation command is:

```bash
g++ -fopenmp OpenMP_Project.cpp -o openmp_project
```

Run the program:

```bash
./openmp_project
```

**Note:** The commands above are general examples. Exact compilation and execution commands may vary depending on the compiler, MPI distribution, operating system, and installed development environment.

---

## Team Contributions

This project was developed collaboratively, with each team member contributing to a specific part of the implementation and analysis.

| Team Member | Contribution |
|---|---|
| Amal | Team Leader & Setup |
| Salama | MPI Developer |
| Razan | MPI Tester |
| Hanan | OpenMP Developer |
| Nusaiba | OpenMP Tester & Performance Analyst |
| Lamees | Report Writer |

### My Contribution – OpenMP Developer

My contribution focused on the OpenMP implementation of the Square Pyramidal Number calculation.

My work included:

- Developing the OpenMP C++ implementation.
- Applying parallel loop execution using `#pragma omp parallel for`.
- Implementing reduction to combine thread-level partial sums.
- Using static scheduling for loop iteration distribution.
- Supporting execution-time measurement using `omp_get_wtime()`.
- Working with configurable thread counts to explore parallel execution behavior.

This experience strengthened my understanding of shared-memory parallel programming, thread-level workload distribution, synchronization, and performance analysis.

---

## Project Report

The project report documents the problem, implementation approaches, experiments, and performance analysis.

[View the CS424 Project Report](Parallel-Computing-Project/Report/CS424Project.docx)

---

## Limitations & Considerations

- Execution times depend on the hardware, compiler, operating system, and parallel configuration.
- MPI and OpenMP have different execution models and overheads.
- The serial implementation uses `clock()`, while the MPI and OpenMP implementations use wall-clock timing functions. This difference should be considered when comparing timing results.
- The implementations use the C/C++ `long long` integer type for accumulated results.
- Large input values can exceed the range of a signed 64-bit integer, causing integer overflow and invalid numerical results.
- For larger input sizes, a wider integer representation or an alternative validated calculation method is required.
- Performance measurements should be repeated under controlled conditions for reliable comparisons.
- Speedup and efficiency values should be calculated from verified execution-time measurements rather than assumed.

---

## Future Improvements

- Use a wider integer representation to support larger input sizes safely.
- Standardize timing methodology across the three implementations.
- Automate performance experiments across multiple input sizes.
- Generate structured performance tables and comparison charts.
- Evaluate scalability across additional process and thread configurations.
- Analyze parallel overhead and workload distribution.
- Improve experiment reproducibility by documenting hardware and software configurations.

---

## Project Links

- **GitHub Repository:** [Parallel Computing Project](https://github.com/hanan-alharbi-cs/Parallel-Computing-Project)
- **Project Report:** [CS424 Project Report](Parallel-Computing-Project/Report/CS424Project.docx)

---

**Parallel Computing — Exploring Performance Through Serial, MPI, and OpenMP Implementations.**
