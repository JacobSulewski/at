# Design Evolution

This document describes the major architectural iterations that led to the final implementation of the adaptive collective tuning framework.

The goal of the project was not only to explore runtime collective algorithm selection, but also to investigate different approaches to API design, encapsulation, extensibility, and lifecycle management in C.

---

## 01 Initial

The initial prototype established the core concepts of the framework.

At this stage the primary focus was functionality rather than architecture. The implementation introduced:

* Collective abstractions
* Algorithm selection tables
* Runtime dispatch
* Early adaptive tuning infrastructure

This version demonstrated that a common tuning framework could be used to select among multiple collective communication algorithms.

### Lessons Learned

As the codebase grew, several problems became apparent:

* Internal implementation details were exposed throughout the API
* Ownership and lifecycle responsibilities were not always clear
* Adding new collectives required modifying multiple components
* Interfaces became increasingly difficult to evolve

These issues motivated a series of architectural experiments.

---

## 02 Opaque Interfaces

The next iteration focused on reducing coupling by hiding implementation details behind opaque types.

The primary goal was to separate public interfaces from internal representations.

### Motivation

The initial implementation exposed too much information through public headers. This made refactoring difficult because external code could become dependent on implementation details.

### Results

This approach improved encapsulation and made it easier to modify internal structures without affecting users of the framework.

### Lessons Learned

Information hiding provides significant maintainability benefits, but excessive abstraction can sometimes make debugging and development more difficult.

---

## 03 PIMPL Everything

This iteration explored a PIMPL-inspired architecture in C.

The objective was to maximize separation between interface and implementation by aggressively hiding internal state.

### Motivation

After experimenting with opaque types, I wanted to understand how far implementation hiding could be pushed while still maintaining usability.

### Results

The design successfully reduced dependencies between modules and improved isolation between components.

### Lessons Learned

While strong encapsulation provides flexibility, it also introduces additional complexity and indirection. Not every component benefited equally from this approach.

This experiment helped identify a balance between abstraction and practicality.

---

## 04 Hide Enum

This iteration focused on reducing the amount of implementation-specific information exposed through the public API.

### Motivation

Several interfaces still leaked internal concepts that users of the framework did not need to know about.

The goal was to simplify the API and expose only the abstractions required by callers.

### Results

The public interface became smaller and easier to reason about.

### Lessons Learned

A good API should expose concepts rather than implementation details. Simplifying the public surface area made the framework easier to evolve and reduced unnecessary coupling.

---

## Final Vtable Architecture

The final implementation combines lessons learned from each previous iteration.

The framework adopts a vtable-based design that provides:

* Extensible collective implementations
* Explicit ownership and lifecycle management
* Cleaner abstraction boundaries
* Reduced coupling between components
* Support for adaptive algorithm selection

This architecture provided a balance between flexibility, maintainability, and implementation complexity.

---

## Technical Themes Explored

Throughout development, several recurring systems programming topics emerged:

* Runtime algorithm selection
* Adaptive performance tuning
* Multi-armed bandit strategies
* API design in C
* Encapsulation techniques
* Object-oriented patterns in C
* Resource ownership and lifecycle management
* Extensibility of collective communication frameworks

---

## Reflection

The most valuable outcome of this project was not a particular implementation, but the process of evaluating competing architectural approaches.

By preserving major iterations, the repository documents how design decisions evolved over time and how tradeoffs between abstraction, maintainability, extensibility, and complexity influenced the final architecture.
