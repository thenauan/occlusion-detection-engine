> 🇧🇷 **Português:** [Leia este README em Português](README.pt-BR.md)

# 1D/2D Scene Occlusion Detection Engine

Practical Assignment developed for the **Data Structures** course in the Department of Computer Science at the **Federal University of Minas Gerais (DCC/UFMG)**.

---

## 📌 Project Overview
The goal of this project is to implement a simplified rendering engine capable of identifying and discarding occluded (hidden) objects along the viewing axis. In this model, objects are defined as line segments parallel to the X-axis with depth mapped along the Y-axis.

The system processes commands for object insertion, time-based movement, and resulting scene calculation, outputting exclusively the intervals that remain visible to the observer.

Per course requirements, the entire system was developed **without using ready-made STL containers** (such as `std::vector`, `std::list`), requiring the manual design and implementation of Abstract Data Types (ADTs) with dynamic memory allocation and management.

---

## 🏗️ Structure and Implementation Decisions

* **TADVetor (`TADVetor.h`)**: Generic dynamic array implemented via C++ templates, featuring amortized $O(1)$ dynamic growth and strict adherence to the **Rule of Three** (explicit copy constructor, copy assignment operator, and destructor) to ensure proper object lifetime and memory deallocation.
* **Entities (`Objeto.h`)**: Defines data types for scene objects (center coordinates, width, and X-axis bounds) and for the computed visible segments.
* **Geometric Engine (`Cena.h` / `Cena.cpp`)**:
  1. **Depth Sorting:** Sorts objects by depth ($Y$) using the **QuickSort** algorithm.
  2. **Incremental Processing:** Sweeps elements from farthest to nearest, maintaining and merging a dynamic list of already occluded intervals.
  3. **Interval Subtraction:** Computes the visible portions of each object by subtracting spans covered by previously registered occluders.
* **Robustness and Numerical Precision:** Uses an `EPSILON` tolerance ($10^{-9}$) in floating-point operations to handle IEEE-754 precision artifacts during geometric comparisons.

---

## ⏱️ Complexity Analysis

* **Object Insertion:** Amortized $O(1)$.
* **Movement (`M`):** $O(N)$, due to linear search by object identifier.
* **Scene Generation (`C`):** $O(N^2)$ worst case, where $N$ is the number of objects in the scene. The incremental intersection calculation against the list of occluded intervals dominates the asymptotic sorting cost ($O(N \log N)$).
* **Space:** $O(N)$, corresponding to storing scene objects and auxiliary interval arrays.

---

## 📊 Experimental Analysis: Sorting Strategy
The project empirically evaluated the trade-off between two sorting policies:
1. **Immediate Re-sorting (Threshold 0):** Sorting the array on every movement event.
2. **On-Demand Sorting (Threshold $\infty$):** Sorting the object array only when the scene generation command is invoked.

**Result:** The on-demand strategy reduced the number of sorts from over 2,000 calls down to just 50 during workloads with 2,000 movements, experimentally confirming the elimination of redundant overhead and validating the quadratic $O(N^2)$ runtime curve.

---

## 🚀 Build and Run

The project includes a `Makefile` configured for the **C++11** standard:

```bash
# Compile the code and generate binaries
make all

# Run by redirecting a test input file
./bin/tp1.out < path/to/test.txt
```
