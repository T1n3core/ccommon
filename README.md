# CCOMMON
### Common Language Features Library for C

A collection of common language features and utilities for C, including error-handling wrappers and generic data structures. Note that this library is header only.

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
- `RESULT_OK(T, VALUE)` — Constructs a result containing a value.
- `RESULT_ERR(T, ERROR)` — Constructs a result containing an error.
- `RESULT_VOID_OK(T)` — Constructs a successful result without a value.
- `RESULT_VOID_ERR(T, ERROR)` — Constructs a void result containing an error.

### 3. Stack

A dynamically allocated, typed stack implementation following the Last-In, First-Out (LIFO) principle, located in `stack.h`.

Provides a generic stack implementation with automatic capacity growth, manual memory management, and explicit error handling through the Result and Option types.

**Usage:**

- `STACK_DEFINE(NAME, T)` — Defines a stack type named `stack_NAME` storing elements of type `T`, along with its associated functions.
- `stack_NAME_create()` — Creates and initializes a new stack with an initial capacity of 16 elements.
- `stack_NAME_destroy(&stack)` — Releases the stack's allocated memory and resets its fields.
- `stack_NAME_push(&stack, VALUE)` — Pushes an element onto the top of the stack, automatically doubling its capacity when necessary.
- `stack_NAME_pop(&stack)` — Removes and returns the top element as an option. Returns `OPTION_NONE` if the stack is empty.
- `stack_NAME_peek(&stack)` — Returns the top element without removing it. Returns `OPTION_NONE` if the stack is empty.
- `stack_NAME_clear(&stack)` — Removes all elements without releasing allocated memory.
- `stack_NAME_resize(&stack)` — Doubles the stack's current capacity.
- `stack_NAME_reserve(&stack, CAPACITY)` — Ensures that the stack has at least the requested capacity.
- `stack_NAME_pack(&stack)` — Reduces the allocated capacity to match the current number of elements. Releases the allocation if the stack is empty.
- `stack_NAME.size` — Stores the number of elements currently in the stack.
- `stack_NAME.capacity` — Stores the number of elements the stack can hold without reallocating.
- `stack_NAME.data` — Pointer to the stack's internal element buffer.

**Error Handling:**

Stack operations that may require memory allocation return a Result:

- `STACK_ERROR_ALLOCATION` — Memory allocation or reallocation failed.
- `STACK_ERROR_OVERFLOW` — The requested allocation size exceeds the maximum representable size.

`push`, `resize`, `reserve`, and `pack` return a Result indicating success or failure. `create` returns a Result containing either the initialized stack or an error.

Operations that retrieve elements (`peek` and `pop`) return an Option, allowing callers to explicitly check whether the stack contains an element before accessing its value.

**Example:**

```c
STACK_DEFINE(int, int)

int main(void) {
    result_stack_int result = stack_int_create();
    if (!result.is_ok)
        return 1;

    stack_int stack = result.data.value;

    stack_int_push(&stack, 10);
    stack_int_push(&stack, 20);
    stack_int_push(&stack, 30);

    option_int top = stack_int_peek(&stack);
    if (top.is_present)
        printf("Top: %d\\n", top.value);

    option_int value = stack_int_pop(&stack);
    if (value.is_present)
        printf("Popped: %d\\n", value.value);

    stack_int_destroy(&stack);
    return 0;
}
```

**Notes:**

- All generated functions are `static inline`.
- The stack stores elements by value.
- The caller is responsible for managing the stack's lifetime.
- The initial capacity is defined by `STACK_STARTING_CAPACITY` (16).
- Automatic capacity growth uses `STACK_RESIZE_FACTOR` (2).
- The implementation is header-only.

---

## Work in Progress

### Data Structures

Planned implementations:

- [ ] Vector
- [ ] Queue
- [ ] Deque
- [ ] Linked List
