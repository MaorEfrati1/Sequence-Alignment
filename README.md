# Sequence‑Alignment

A parallel and serial implementation of a custom **sequence alignment program** in C using **MPI (Message Passing Interface)** and **OpenMP**, developed as a final project for the *Parallel and Distributed Computing* course.

---

## 📌 Overview

This project provides an implementation of a sequence comparison/alignment tool that:

* Loads one main sequence and multiple sequences from an input file.
* Compares each sequence against the main sequence using a **scoring table**.
* Computes the best alignment score, sequence offset, and mutation increment factor **k** for each comparison.
* Supports both **serial and parallel execution** using:

  * **MPI** for distributed processing across multiple processes
  * **OpenMP** for intra‑process multithreading
* Outputs alignment results and timing information.

The algorithm is **not a traditional dynamic programming alignment** (like Needleman–Wunsch or Smith–Waterman), but rather a custom scoring method based on letter values and a lookup table.

---

## 🗂 Repository Structure

```
Sequence‑Alignment/
│
├── main.c
├── cFunctions.c
├── cFunctions.h
├── Makefile
├── Tables.txt
├── input.txt
├── parallel_final_exercise_2023_summer.pdf
└── README.md
```

✔ `main.c` — Entry point; orchestrates MPI communication, I/O and results gathering
✔ `cFunctions.c` — Core logic for sequence processing, scoring and utility functions
✔ `cFunctions.h` — Function declarations used by both source files
✔ `Makefile` — Build script for compiling the project
✔ `Tables.txt` — Example scoring matrix (letter scores)
✔ `input.txt` — Example input file with sequences
✔ `parallel_final_exercise_2023_summer.pdf` — Written final project report

---

## 🚀 Features

### ✨ Parallel Execution

* Uses **MPI** to distribute sequences among available processes.
* Each worker process computes scores for its chunk of sequences.
* Master gathers and prints results.
* Parallel speedup is measured using `MPI_Wtime()`.

### ✨ Multithreading

* Within each MPI worker, **OpenMP** accelerates the exhaustive search for best scores across all offsets and `k` values.

### ✨ Flexible Input

Input file (`input.txt`) format:

```
<main_sequence>
<number_of_sequences>
<sequence_1>
<sequence_2>
...
```

Example:

```
ATCGATCGATCG...
5
GATTACA
TAGCTA
...
```

---

## 🧠 How It Works

1. **Read Input**

   * Main sequence and list of secondary sequences.
   * Score table loaded from `Tables.txt`.
2. **Broadcast Data**

   * Master distributes sequences and scoring data to all MPI workers.
3. **Compute Scores**

   * For each sequence:

     * Try every possible **offset** (alignment start position).
     * Try every possible **k** value (shift value affecting scoring).
     * Calculate alignment score using the scoring table.
     * Save the best score, corresponding offset, and k.
4. **Collect & Print**

   * Master collects results from workers and prints summary.

---

## 🛠️ Build Instructions

Make sure you have **MPI** (e.g., `mpicc`) and **OpenMP** enabled compiler installed.

### Compile

```sh
make
```

This compiles both serial and parallel versions.

---

## 📦 Run Examples

### Parallel (MPI)

```sh
mpirun -np 4 ./main Tables.txt input.txt
```

* `‑np 4` → Use 4 MPI processes

### Output Example

```
Sequence Number: 1
Best score Alignment = 123, offset = 12, k = 3

Time for parallel is: 0.024567
```

---

## 🗣️ Notes & Limitations

✔ This tool computes a custom score for each candidate alignment
✔ It is **not** a standard sequence alignment algorithm (no dynamic programming matrices such as Needleman–Wunsch/Smith–Waterman)
✔ Sequence lengths and scoring logic are constrained by buffer sizes defined in the code

---

## 📄 Documentation

A detailed description of the approach, logic, and final analysis is included in:

📎 `parallel_final_exercise_2023_summer.pdf`

---

## 📋 License & Attribution

This project was created for academic coursework and does not include a formal open source license. To reuse this code, please contact the author.
