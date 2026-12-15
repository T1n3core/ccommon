# CCOMMON
### Common Language Features Library for C

A collection of common language features and utilities for C, including error-handling wrappers and generic data structures.

**Status:** Work in Progress

---

## Working Features

### 1. Option

A wrapper for potentially missing values, located in `option.h`.

Provides an explicit way to represent optional values, encouraging callers to check whether a value is present before accessing it instead of relying on `NULL` checks.

**Usage:**

- `DEFINE_OPTION(NAME, T)` — Defines an option type named `option_NAME`, wrapping a value of type `T`.
- `option_NAME.is_present` — Checks whether the option contains a value.
- `option_NAME.value` — Retrieves the contained value.
- `OPTION_SOME(T, VALUE)` — Constructs an option containing a value.
- `OPTION_NONE(T)` — Constructs an empty option.

### 2. Result

A wrapper for operations that can produce an error, located in `result.h`.

Contains either a successful value or an error, allowing functions to explicitly communicate failure without relying on global error state.

**Usage:**

- `DEFINE_RESULT(NAME, V, E)` — Defines a result type named `result_NAME`, containing either a value of type `V` or an error of type `E`.
- `DEFINE_RESULT_VOID(NAME, E)` — Defines a result type without a success value, essentially representing success or an error.
- `result_NAME.is_ok` — Checks whether the operation succeeded.
- `result_NAME.data.value` — Retrieves the successful value.
- `result_NAME.data.error` — Retrieves the error.

### 3. Stack

*Documentation and implementation pending.*

---

## Work in Progress

### Data Structures

Planned implementations:

- [ ] Vector
- [ ] Queue
- [ ] Deque
- [ ] Linked List
