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

DEFINE_RESULT_VOID(stack_error, stack_error)

/**
 * @brief Defines a typed dynamic stack implementation.
 *
 * Generates a stack structure and all associated stack operations.
 *
 * Generated functions:
 * - stack_NAME_create()
 * - stack_NAME_destroy()
 * - stack_NAME_resize()
 * - stack_NAME_reserve()
 * - stack_NAME_shrink()
 * - stack_NAME_push()
 * - stack_NAME_peek()
 * - stack_NAME_pop()
 * - stack_NAME_clear()
 *
 * @param NAME Identifier used for the generated type and function names.
 * @param T Element type.
 *
 * @note The generated resize function is intended for internal use.
 */
#define STACK_DEFINE(NAME, T)                                                                                          \
	typedef struct {                                                                                                   \
		T *data;                                                                                                       \
		size_t size;                                                                                                   \
		size_t capacity;                                                                                               \
	} stack_##NAME;                                                                                                    \
                                                                                                                       \
	DEFINE_OPTION(T, NAME)                                                                                             \
	DEFINE_RESULT(stack_##NAME, stack_##NAME, stack_error)                                                             \
                                                                                                                       \
	static inline result_stack_##NAME stack_##NAME##_create(void) {                                                    \
		T *data = (T *)malloc(STACK_STARTING_CAPACITY * sizeof(T));                                                    \
		if (!data)                                                                                                     \
			return RESULT_ERR(result_stack_##NAME, STACK_ERROR_ALLOCATION);                                            \
                                                                                                                       \
		return RESULT_OK(result_stack_##NAME, ((stack_##NAME){data, 0, STACK_STARTING_CAPACITY}));                     \
	}                                                                                                                  \
                                                                                                                       \
	static inline void stack_##NAME##_destroy(stack_##NAME *stack) {                                                   \
		free(stack->data);                                                                                             \
		stack->data = NULL;                                                                                            \
		stack->size = 0;                                                                                               \
		stack->capacity = 0;                                                                                           \
	}                                                                                                                  \
                                                                                                                       \
	static inline result_void_stack_error stack_##NAME##_resize(stack_##NAME *stack) {                                 \
		if (stack->capacity > SIZE_MAX / STACK_RESIZE_FACTOR)                                                          \
			return RESULT_VOID_ERR(result_void_stack_error, STACK_ERROR_OVERFLOW);                                     \
                                                                                                                       \
		size_t new_capacity = stack->capacity * STACK_RESIZE_FACTOR;                                                   \
		if (new_capacity > SIZE_MAX / sizeof(T))                                                                       \
			return RESULT_VOID_ERR(result_void_stack_error, STACK_ERROR_OVERFLOW);                                     \
                                                                                                                       \
		T *data = (T *)realloc(stack->data, new_capacity * sizeof(T));                                                 \
		if (!data)                                                                                                     \
			return RESULT_VOID_ERR(result_void_stack_error, STACK_ERROR_ALLOCATION);                                   \
                                                                                                                       \
		stack->data = data;                                                                                            \
		stack->capacity = new_capacity;                                                                                \
                                                                                                                       \
		return RESULT_VOID_OK(result_void_stack_error);                                                                \
	}                                                                                                                  \
                                                                                                                       \
	static inline result_void_stack_error stack_##NAME##_reserve(stack_##NAME *stack, size_t new_capacity) {           \
		if (new_capacity <= stack->capacity)                                                                           \
			return RESULT_VOID_OK(result_void_stack_error);                                                            \
                                                                                                                       \
		if (new_capacity > SIZE_MAX / sizeof(T))                                                                       \
			return RESULT_VOID_ERR(result_void_stack_error, STACK_ERROR_OVERFLOW);                                     \
                                                                                                                       \
		T *data = (T *)realloc(stack->data, new_capacity * sizeof(T));                                                 \
		if (!data)                                                                                                     \
			return RESULT_VOID_ERR(result_void_stack_error, STACK_ERROR_ALLOCATION);                                   \
                                                                                                                       \
		stack->data = data;                                                                                            \
		stack->capacity = new_capacity;                                                                                \
                                                                                                                       \
		return RESULT_VOID_OK(result_void_stack_error);                                                                \
	}                                                                                                                  \
                                                                                                                       \
	static inline result_void_stack_error stack_##NAME##_shrink(stack_##NAME *stack) {                                 \
		if (stack->size == 0) {                                                                                        \
			stack_##NAME##_destroy(stack);                                                                             \
			return RESULT_VOID_OK(result_void_stack_error);                                                            \
		}                                                                                                              \
                                                                                                                       \
		T *data = (T *)realloc(stack->data, stack->size * sizeof(T));                                                  \
		if (!data)                                                                                                     \
			return RESULT_VOID_ERR(result_void_stack_error, STACK_ERROR_ALLOCATION);                                   \
                                                                                                                       \
		stack->data = data;                                                                                            \
		stack->capacity = stack->size;                                                                                 \
                                                                                                                       \
		return RESULT_VOID_OK(result_void_stack_error);                                                                \
	}                                                                                                                  \
                                                                                                                       \
	static inline result_void_stack_error stack_##NAME##_push(stack_##NAME *stack, T element) {                        \
		if (stack->capacity <= stack->size) {                                                                          \
			result_void_stack_error err = stack_##NAME##_resize(stack);                                                \
			if (!err.is_ok)                                                                                            \
				return err;                                                                                            \
		}                                                                                                              \
                                                                                                                       \
		stack->data[stack->size] = element;                                                                            \
		stack->size++;                                                                                                 \
                                                                                                                       \
		return RESULT_VOID_OK(result_void_stack_error);                                                                \
	}                                                                                                                  \
                                                                                                                       \
	static inline option_##NAME stack_##NAME##_peek(const stack_##NAME *stack) {                                       \
		if (stack->size == 0)                                                                                          \
			return OPTION_NONE(option_##NAME);                                                                         \
                                                                                                                       \
		return OPTION_SOME(option_##NAME, stack->data[stack->size - 1]);                                               \
	}                                                                                                                  \
                                                                                                                       \
	static inline option_##NAME stack_##NAME##_pop(stack_##NAME *stack) {                                              \
		if (stack->size == 0)                                                                                          \
			return OPTION_NONE(option_##NAME);                                                                         \
                                                                                                                       \
		return OPTION_SOME(option_##NAME, stack->data[--stack->size]);                                                 \
	}                                                                                                                  \
                                                                                                                       \
	static inline void stack_##NAME##_clear(stack_##NAME *stack) {                                                     \
		stack->size = 0;                                                                                               \
	}

#ifdef __cplusplus
}
#endif

#endif
