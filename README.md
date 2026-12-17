CCOMMON

Common Language Features Library for C

A header-only collection of common language features and utilities for C, including error handling and generic data structures.

Status: Work in Progress

---

Working Features

1. Option ("option.h")

A generic wrapper for optional values, allowing callers to explicitly check whether a value is present.

- "DEFINE_OPTION(NAME, T)" — Defines an option type.
- "OPTION_SOME(T, VALUE)" / "OPTION_NONE(T)" — Creates a present or empty option.
- ".is_present" / ".value" — Checks and accesses the contained value.

2. Result ("result.h")

A generic wrapper for operations that can succeed or fail, containing either a value or an error.

- "DEFINE_RESULT(NAME, V, E)" — Defines a result type.
- "DEFINE_RESULT_VOID(NAME, E)" — Defines a result without a success value.
- "RESULT_OK(T, VALUE)" / "RESULT_ERR(T, ERROR)" — Constructs a result.
- ".is_ok" / ".data.value" / ".data.error" — Checks and accesses the result.

3. Stack ("stack.h")

A dynamically allocated, typed LIFO stack with automatic capacity growth and explicit error handling.

- "STACK_DEFINE(NAME, T)" — Defines a stack type and its associated functions.
- "stack_NAME_create()" / "stack_NAME_destroy()" — Creates and destroys a stack.
- "stack_NAME_push()" / "stack_NAME_pop()" — Adds and removes elements.
- "stack_NAME_peek()" — Retrieves the top element without removing it.
- "stack_NAME_clear()" / "stack_NAME_reserve()" / "stack_NAME_pack()" — Manages stack storage.

Operations use Option for potentially missing elements and Result for allocation errors ("STACK_ERROR_ALLOCATION", "STACK_ERROR_OVERFLOW").

4. Vector ("vector.h")

A dynamically allocated, typed array supporting indexed access, insertion, removal, and automatic capacity growth.

- "VECTOR_DEFINE(NAME, T)" — Defines a vector type and its associated functions.
- "vector_NAME_create()" / "vector_NAME_destroy()" — Creates and destroys a vector.
- "vector_NAME_push()" / "vector_NAME_pop()" — Appends and removes the last element.
- "vector_NAME_get()" / "vector_NAME_set()" — Retrieves or replaces an element at an index.
- "vector_NAME_insert()" / "vector_NAME_remove()" — Inserts or removes an element at a specified index.
- "vector_NAME_clear()" — Removes all elements without releasing allocated memory.
- "vector_NAME_resize()" — Doubles the current capacity.
- "vector_NAME_reserve()" — Ensures a minimum capacity.
- "vector_NAME_pack()" — Reduces capacity to match the current size.
- ".data" / ".size" / ".capacity" — Accesses the internal buffer, element count, and allocated capacity.

Operations use Option for potentially missing elements and Result for errors ("VECTOR_ERROR_ALLOCATION", "VECTOR_ERROR_OVERFLOW", "VECTOR_ERROR_INDEX_OOB").

---

Notes

- Header-only implementation.
- Generated functions are "static inline".
- Generic types are generated through macros.
- Elements are stored by value.
- Memory management is handled explicitly by the caller.

Planned Features

- [ ] Queue
- [ ] Deque
- [ ] Linked List
