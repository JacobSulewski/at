# Adaptive Collective Tuner

## Overview

This repository contains a prototype adaptive collective tuning framework developed during work on MPI collective communication optimization.

The project explores how collective communication algorithms can be selected dynamically at runtime rather than relying exclusively on statically generated tuning tables. The framework provides a common interface for collective operations, supports multiple algorithm implementations, and uses runtime performance feedback to guide algorithm selection.

Throughout development, several architectural approaches were explored, including opaque interfaces, PIMPL-style encapsulation, API simplification techniques, and vtable-based dispatch. The final implementation adopts a vtable-based architecture that balances extensibility, maintainability, and explicit ownership semantics.

In addition to the final implementation, the repository preserves major design iterations to document the evolution of the framework and the engineering decisions that shaped it.

---

## Motivation

MPI libraries often provide multiple implementations of the same collective operation. The optimal algorithm depends on factors such as:

* Message size
* Process count
* Hardware topology
* Network characteristics
* Runtime behavior

Traditional tuning approaches rely heavily on offline benchmarking and static lookup tables. This project investigates adaptive approaches that use runtime performance feedback to improve algorithm selection during execution.

---

## Features

* Collective communication abstraction layer
* Multiple algorithm implementations per collective
* Runtime algorithm dispatch
* Adaptive tuning infrastructure
* Multi-armed bandit experimentation
* Configurable tuning tables
* Explicit lifecycle and ownership management
* Vtable-based dispatch architecture
* Preserved architectural design iterations

---

## Repository Structure

### Final Implementation

```text
src/
configs/
```

Contains the final vtable-based implementation of the tuning framework.

### Design Iterations

```text
experiments/
├── 01_initial/
├── 02_opaque_all/
├── 03_pimpl_everything/
└── 04_hide_enum/
```

These directories preserve major architectural experiments performed during development. Each iteration explores a specific design question regarding abstraction, encapsulation, extensibility, or maintainability.

### Documentation

```text
docs/
```

Contains notes on lifecycle management, ownership semantics, benchmark results, and architectural evolution.

---

## Design Evolution

The framework evolved through several stages:

1. Initial adaptive tuning prototype
2. Opaque interface exploration
3. PIMPL-style encapsulation experiment
4. Public API simplification
5. Final vtable-based architecture

Each stage informed the next and helped identify practical tradeoffs between abstraction, flexibility, maintainability, and implementation complexity.

---

## Results

The adaptive tuning prototype was evaluated using the OSU MPI Allgather benchmark.

For larger message sizes, runtime algorithm selection consistently identified more efficient collective implementations than static tuning configurations.

### Highlights

* Up to **81.5% lower Allgather latency**
* Up to **5.39× speedup** over static tuning
* Significant improvements for large-message workloads
* Demonstrated effectiveness of runtime performance-guided algorithm selection

Detailed benchmark results are available in:

```text
docs/summary-table.md
```

Benchmark screenshots are available in:

```text
images/
```

---

## Build

```bash
make
```

### Requirements

* C11 compiler
* Make
* Standard C library

---

## Topics Explored

* MPI collective optimization
* Adaptive algorithm selection
* Multi-armed bandits
* Systems programming in C
* API design
* Encapsulation techniques
* Object-oriented design patterns in C
* Resource ownership and lifecycle management

---

## Disclaimer

This repository contains a standalone research prototype derived from work on collective communication tuning.

Only code authored for this prototype is included. MVAPICH itself is not distributed as part of this repository.

The repository is intended for educational, research, and portfolio purposes.
