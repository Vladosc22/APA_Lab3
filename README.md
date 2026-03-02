# Kruskal vs Prim – Minimum Spanning Tree (MST) Comparison

This project implements and compares two classical algorithms for computing the **Minimum Spanning Tree (MST)** of a weighted, undirected graph:

- **Kruskal's Algorithm** (using Union-Find / Disjoint Set Union)
- **Prim's Algorithm** (using Priority Queue / Min-Heap)

The application can generate graphs under different scenarios (favorable / average / unfavorable), run both algorithms, compare their performance, and export results to a file.

---

## Features

### Graph Generation

The program supports three types of graph generation:

- **Favorable Case**  
  Sparse graph (tree-like structure with `n - 1` edges).

- **Average Case**  
  Graph with configurable density (starts from a connected tree and adds random edges).

- **Unfavorable Case**  
  Dense graph (complete graph with all possible edges).

---

### Algorithm Execution

You can run:

- **Kruskal’s algorithm**
  - Total MST cost
  - Estimated / counted number of iterations

- **Prim’s algorithm**
  - Total MST cost
  - Number of iterations

---

### Full Comparison Mode

Option 6 automatically:

- Generates all three graph types
- Runs both algorithms on each
- Displays results in a formatted table
- Saves results into a file:  


rezultate_grafuri.txt


---

## Project Structure

### `UnionFind`
- Implements Disjoint Set Union
- Path Compression
- Union by Rank

### `Graf`
- Stores edges (for Kruskal)
- Stores adjacency list (for Prim)
- Computes graph density
- Implements:
  - `kruskalMST()`
  - `primMST()`

### `GeneratorGraf`
- Generates:
  - Favorable case
  - Average case
  - Unfavorable case

---

## How to Compile

Using **g++ (C++17)**:

```bash
g++ -std=c++17 -O2 -o mst_compare main.cpp
How to Run
./mst_compare

The program will ask for the number of nodes and then display the interactive menu.

Menu Options

Generate favorable graph

Generate unfavorable graph

Generate average graph (input density 0–1)

Run Kruskal on current graph

Run Prim on current graph

Run full comparison (all cases + save results)

Exit

Output
Console Output

Displays:

Number of nodes

Number of edges

Graph density

MST cost (Kruskal & Prim)

Iteration counts

File Output

Results are saved in:

rezultate_grafuri.txt

CSV-style header:

Case,Nodes,Edges,Density,CostKruskal,CostPrim,IterationsKruskal,IterationsPrim
Complexity Overview

Kruskal

Sorting edges: O(E log E)

Union-Find operations: nearly O(α(n))

Overall: O(E log E)

Prim (with Min-Heap)

O(E log V)

Educational Purpose

This project is designed for:

Studying and comparing MST algorithms

Understanding graph density impact on performance

Experimental complexity analysis

Algorithm benchmarking
[Lab 3 APA Chiochiu Vladislav.docx](https://github.com/user-attachments/files/25694526/Lab.3.APA.Chiochiu.Vladislav.docx)



