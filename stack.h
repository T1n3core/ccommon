#ifndef STACK_H
#define STACK_H

#ifdef __cplusplus
extern "C" {
#endif

#include "option.h"
#include "result.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#define STACK_STARTING_CAPACITY 16
#define STACK_RESIZE_FACTOR 2

typedef enum {
	STACK_ERROR_ALLOCATION,
	STACK_ERROR_OVERFLOW
} stack_error;

typedef struct {
	int *data;
	size_t size;
	size_t capacity;
} stack_int;

DEFINE_OPTION(int, int)
DEFINE_RESULT(stack_int, stack_int, stack_error)
DEFINE_RESULT_VOID(stack_error, stack_error)

static inline result_stack_int stack_int_create() {
	int *data = (int *)malloc(STACK_STARTING_CAPACITY * sizeof(int));
	if (!data)
		return RESULT_ERR(result_stack_int, STACK_ERROR_ALLOCATION);

	return RESULT_OK(result_stack_int, ((stack_int){data, 0, STACK_STARTING_CAPACITY}));
}

static inline result_void_stack_error stack_int_resize(stack_int *stack) {
	if (stack->capacity > SIZE_MAX / STACK_RESIZE_FACTOR)
		return RESULT_VOID_ERR(result_void_stack_error, STACK_ERROR_OVERFLOW);

	size_t new_capacity = stack->capacity * STACK_RESIZE_FACTOR;
	if (new_capacity > SIZE_MAX / sizeof(int))
		return RESULT_VOID_ERR(result_void_stack_error, STACK_ERROR_OVERFLOW);

	int *data = (int *)realloc(stack->data, new_capacity * sizeof(int));
	if (!data)
		return RESULT_VOID_ERR(result_void_stack_error, STACK_ERROR_ALLOCATION);

	stack->data = data;
	stack->capacity = new_capacity;

	return RESULT_VOID_OK(result_void_stack_error);
}

static inline result_void_stack_error stack_int_reserve(stack_int *stack, size_t new_capacity) {
	if (new_capacity <= stack->capacity)
		return RESULT_VOID_OK(result_void_stack_error);

	if (new_capacity > SIZE_MAX / sizeof(int))
		return RESULT_VOID_ERR(result_void_stack_error, STACK_ERROR_OVERFLOW);

	int *data = (int *)realloc(stack->data, new_capacity * sizeof(int));
	if (!data)
		return RESULT_VOID_ERR(result_void_stack_error, STACK_ERROR_ALLOCATION);

	stack->data = data;
	stack->capacity = new_capacity;

	return RESULT_VOID_OK(result_void_stack_error);
}

static inline result_void_stack_error stack_int_shrink(stack_int *stack) {
	size_t new_capacity = stack->size;

	int *data = (int *)realloc(stack->data, new_capacity * sizeof(int));
	if (!data)
		return RESULT_VOID_ERR(result_void_stack_error, STACK_ERROR_ALLOCATION);

	stack->data = data;
	stack->capacity = new_capacity;

	return RESULT_VOID_OK(result_void_stack_error);
}

static inline result_void_stack_error stack_int_push(stack_int *stack, int element) {
	if (stack->capacity <= stack->size) {
		result_void_stack_error err = stack_int_resize(stack);
		if (!err.is_ok)
			return err;
	}

	stack->data[stack->size] = element;
	stack->size++;

	return RESULT_VOID_OK(result_void_stack_error);
}

static inline option_int stack_int_peek(const stack_int *stack) {
	if (stack->size == 0)
		return OPTION_NONE(option_int);

	return OPTION_SOME(option_int, stack->data[stack->size - 1]);
}

static inline option_int stack_int_pop(stack_int *stack) {
	if (stack->size == 0)
		return OPTION_NONE(option_int);

	return OPTION_SOME(option_int, stack->data[--stack->size]);
}

static inline void stack_int_clear(stack_int *stack) {
	stack->size = 0;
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
