#ifndef STACK_H
#define STACK_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdlib.h>
#include <stddef.h>
#include <errno.h>
#include <stdbool.h>
#include "option.h"
#include "result.h"

#define STACK_DEFAULT_CAPACITY 16
#define STACK_DEFAULT_RESIZE_FACTOR 2

typedef enum {
    ALLOCATION,
    OVERFLOW
} stack_error;

typedef struct {
    int *data;
    size_t size;
    size_t capacity;
} stack_int;

DEFINE_OPTION(stack_int, stack_int)
DEFINE_OPTION(int, int)
DEFINE_RESULT(stack_int, stack_int, stack_error)
DEFINE_RESULT_VOID(stack_error, stack_error)

static inline result_stack_int stack_int_create() {
    int *data = malloc(STACK_DEFAULT_CAPACITY * sizeof(int));
    if (!data)
        return (result_stack_int){false, {ALLOCATION}};

    return (result_stack_int){true, {(stack_int){data, 0, STACK_DEFAULT_CAPACITY}}};
}

static inline result_void_stack_error stack_int_resize(stack_int *stack) {
    if (stack->capacity > SIZE_MAX / (STACK_DEFAULT_RESIZE_FACTOR * sizeof(int)))
        return (result_void_stack_error){false, {OVERFLOW}};

    int *data = realloc(stack->data, stack->capacity * STACK_DEFAULT_RESIZE_FACTOR * sizeof(int));
    if (!data)
        return (result_void_stack_error){false, {ALLOCATION}};

    stack->data = data;
    stack->capacity *= STACK_DEFAULT_RESIZE_FACTOR;

    return (result_void_stack_error){true};
}

static inline result_void_stack_error stack_int_push(stack_int *stack, int element) {
    if (stack->capacity == stack->size) {
        result_void_stack_error err = stack_int_resize(stack);
        if (!err.is_ok)
            return err;
    }
    
    stack->data[stack->size] = element;
    stack->size++;

    return (result_void_stack_error){true};
}

static inline option_int stack_int_peek(const stack_int *stack) {
    if (stack->size == 0)
        return (option_int){false, 0};

    return (option_int){true, stack->data[stack->size - 1]};
}

static inline option_int stack_int_pop(stack_int *stack) {
    if (stack->size == 0)
        return (option_int){false, 0};

    int element = stack->data[--stack->size];

    return (option_int){true, element};
}

static inline void stack_int_destroy(stack_int *stack) {
    free(stack->data);
    stack->data = NULL;
    stack->size = 0;
    stack->capacity = 0;
}

#ifdef __cplusplus
}
#endif

#endif
