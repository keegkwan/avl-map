# AVL Map

A templated associative map implemented as a self-balancing AVL binary search tree in C++. A demonstration loads ZIP-keyed city records into the custom map and `std::map`, then times lookup operations.

## Features

- Recursive key insertion, search, update and deletion
- Single and double rotations for maintaining AVL balance
- Height tracking and a balance diagnostic
- Key/value lookup through a lightweight iterator-like handle
- CSV loading and a comparison with the C++ standard library map

AVL balancing keeps tree height logarithmic, so insertion, lookup, and deletion are O(log n). The lookup comparison is a simple demonstration, not a rigorous performance benchmark.

## Build and run

Requires a C++17 compiler and GNU Make.

```sh
make
./avl-map
```

The included CSV is a small synthetic fixture with fictional city records. To use a larger compatible ZIP-code dataset you have permission to use, supply its local path:

```sh
./avl-map /path/to/uszips.csv
```

The parser expects ZIP, latitude, longitude, city and state as the first five fields. It supports the original dataset's `county_name` header, but is not a general quoted CSV parser. ZIPs are represented as integer keys.

## Test

```sh
make test
```

Tests exercise all four rotation patterns, deletion, key updates and randomized operations against `std::map`, checking stored heights and balance factors after each operation.

## Notes

The handle returned by `find` supports dereference and comparison to `end`; it is not a full STL iterator and does not support traversal. Timing results vary with dataset, compiler and machine.

Original implementation by Keegan Hosch. The portfolio version adds memory cleanup, a balance diagnostic, regression tests, a synthetic example and build instructions. The original dataset is not redistributed.
