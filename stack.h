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
 * Generates a stack structure and its associated operations.
 *
 * @param NAME Identifier used for the generated type and function names.
 * @param T Element type stored in the stack.
 *
 * @note All generated functions are static inline.
 * @note The caller is responsible for managing the stack's lifetime.
 */

/**
 * @fn result_stack_NAME stack_NAME_create(void)
 * @brief Creates and initializes a new stack.
 *
 * Allocates an initial buffer capable of storing
 * STACK_STARTING_CAPACITY elements.
 *
 * @return A result containing:
 * - A newly initialized stack on success.
 * - STACK_ERROR_ALLOCATION if memory allocation fails.
 *
 * @note The returned stack must eventually be released using
 * stack_NAME_destroy().
 * @note The caller must check the result before accessing its value.
 */

/**
 * @fn void stack_NAME_destroy(stack_NAME *stack)
 * @brief Destroys a stack and releases its allocated memory.
 *
 * Releases the stack's internal buffer and resets all its fields
 * to zero or NULL.
 *
 * @param stack Pointer to the stack to destroy.
 *
 * @pre stack must not be NULL.
 * @pre stack must be a valid, initialized stack.
 *
 * @warning Calling this function on an already destroyed stack is
 * technically safe with respect to free(NULL), provided its fields
 * have not subsequently been modified.
 * @warning The stack must not be used after destruction.
 */

/**
 * @fn result_void_stack_error stack_NAME_resize(stack_NAME *stack)
 * @brief Doubles the stack's allocated capacity.
 *
 * Allocates a buffer with twice the current capacity while
 * preserving existing elements.
 *
 * @param stack Pointer to the stack to resize.
 *
 * @return A result indicating success or one of the following errors:
 * - STACK_ERROR_ALLOCATION if memory allocation fails.
 * - STACK_ERROR_OVERFLOW if the requested capacity exceeds SIZE_MAX.
 *
 * @pre stack must not be NULL.
 * @pre stack must be a valid, initialized stack.
 *
 * @note Intended for internal use by stack_NAME_push().
 * @note On failure, the original allocation and stack state remain
 * unchanged.
 */

/**
 * @fn result_void_stack_error stack_NAME_reserve(stack_NAME *stack, size_t new_capacity)
 * @brief Ensures that the stack has at least the requested capacity.
 *
 * Reallocates the internal buffer if new_capacity exceeds the
 * current capacity. Existing elements are preserved.
 *
 * @param stack Pointer to the stack.
 * @param new_capacity Minimum requested capacity, measured in elements.
 *
 * @return A result indicating success or one of the following errors:
 * - STACK_ERROR_ALLOCATION if memory allocation fails.
 * - STACK_ERROR_OVERFLOW if the requested allocation size overflows.
 *
 * @pre stack must not be NULL.
 * @pre stack must be a valid, initialized stack.
 *
 * @note If new_capacity is less than or equal to the current capacity,
 * no allocation is performed.
 * @note A successful call does not change the stack's size.
 */

/**
 * @fn result_void_stack_error stack_NAME_pack(stack_NAME *stack)
 * @brief Reduces the allocated capacity to match the stack's size.
 *
 * Reallocates the internal buffer so that capacity equals size.
 * If the stack is empty, its allocation is released entirely.
 *
 * @param stack Pointer to the stack to pack.
 *
 * @return A result indicating success or one of the following errors:
 * - STACK_ERROR_ALLOCATION if memory reallocation fails.
 *
 * @pre stack must not be NULL.
 * @pre stack must be a valid, initialized stack.
 *
 * @note A successful call guarantees capacity == size.
 * @note On allocation failure, the original stack remains unchanged.
 */

/**
 * @fn result_void_stack_error stack_NAME_push(stack_NAME *stack, T element)
 * @brief Pushes an element onto the top of the stack.
 *
 * Appends element to the stack, increasing its size by one.
 * Automatically doubles the capacity when the buffer is full.
 *
 * @param stack Pointer to the stack.
 * @param element Element to append.
 *
 * @return A result indicating success or one of the following errors:
 * - STACK_ERROR_ALLOCATION if growing the stack fails.
 * - STACK_ERROR_OVERFLOW if the required capacity exceeds SIZE_MAX.
 *
 * @pre stack must not be NULL.
 * @pre stack must be a valid, initialized stack.
 *
 * @note The element is copied into the stack by value.
 * @note On failure, the stack's size and existing elements remain unchanged.
 */

/**
 * @fn option_NAME stack_NAME_peek(const stack_NAME *stack)
 * @brief Retrieves the top element without removing it.
 *
 * @param stack Pointer to the stack.
 *
 * @return An option containing:
 * - The top element if the stack is not empty.
 * - OPTION_NONE if the stack is empty.
 *
 * @pre stack must not be NULL.
 * @pre stack must be a valid, initialized stack.
 *
 * @note The stack remains unchanged.
 * @note The returned element is copied by value.
 */

/**
 * @fn option_NAME stack_NAME_pop(stack_NAME *stack)
 * @brief Removes and retrieves the top element.
 *
 * Decreases the stack's size by one and returns the previously
 * stored top element.
 *
 * @param stack Pointer to the stack.
 *
 * @return An option containing:
 * - The removed element if the stack is not empty.
 * - OPTION_NONE if the stack is empty.
 *
 * @pre stack must not be NULL.
 * @pre stack must be a valid, initialized stack.
 *
 * @note The allocated capacity is not reduced.
 * @note The returned element is copied by value.
 */

/**
 * @fn void stack_NAME_clear(stack_NAME *stack)
 * @brief Removes all elements from the stack.
 *
 * Sets the stack's size to zero without releasing its allocated memory.
 *
 * @param stack Pointer to the stack.
 *
 * @pre stack must not be NULL.
 * @pre stack must be a valid, initialized stack.
 *
 * @note The stack retains its current capacity.
 * @note Existing element storage is not explicitly zeroed.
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
	static inline result_void_stack_error stack_##NAME##_pack(stack_##NAME *stack) {                                   \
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
		stack->data[stack->size++] = element;                                                                          \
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
