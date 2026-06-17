# 03_pimpl_everything

## Overview

This iteration investigated a PIMPL-style architecture in C by aggressively separating public interfaces from implementation details.

The goal was to maximize encapsulation and minimize dependencies between modules.

## Key Ideas

* PIMPL-inspired design
* Strict implementation hiding
* Reduced header dependencies
* Improved modularity

## What I Learned

Strong encapsulation provides flexibility for future changes, but excessive indirection can make code more difficult to follow and maintain. This version helped identify the practical limits of implementation hiding within a systems-oriented C codebase.

## Outcome

While the approach improved abstraction, it introduced additional complexity. Lessons from this experiment informed the final architecture.
