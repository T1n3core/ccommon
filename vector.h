#ifndef VECTOR_H
#define VECTOR_H

#ifdef __cplusplus
extern "C" {
#endif

#include "option.h"
#include "result.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define VECTOR_STARTING_CAPACITY 16
#define VECTOR_RESIZE_FACTOR 2

typedef enum {
	VECTOR_ERROR_ALLOCATION,
	VECTOR_ERROR_OVERFLOW,
	VECTOR_ERROR_INDEX_OOB
} vector_error;

DEFINE_RESULT_VOID(vector_error, vector_error)

/**
 * @brief Defines a typed dynamic vector implementation.
 *
 * Generates a vector structure and its associated operations.
 *
 * @param NAME Identifier used for the generated type and function names.
 * @param T Element type stored in the vector.
 *
 * @note All generated functions are static inline.
 * @note The caller is responsible for managing the vector's lifetime.
 */

/**
 * @fn result_vector_NAME vector_NAME_create(void)
 * @brief Creates and initializes a new vector.
 *
 * Allocates an initial buffer capable of storing
 * VECTOR_STARTING_CAPACITY elements.
 *
 * @return A result containing:
 * - A newly initialized vector on success.
 * - VECTOR_ERROR_ALLOCATION if memory allocation fails.
 *
 * @note The returned vector must eventually be released using
 * vector_NAME_destroy().
 * @note The caller must check the result before accessing its value.
 */

/**
 * @fn void vector_NAME_destroy(vector_NAME *vector)
 * @brief Destroys a vector and releases its allocated memory.
 *
 * Releases the vector's internal buffer and resets all its fields
 * to zero or NULL.
 *
 * @param vector Pointer to the vector to destroy.
 *
 * @pre vector must not be NULL.
 * @pre vector must be a valid, initialized vector.
 *
 * @warning Calling this function on an already destroyed vector is
 * technically safe with respect to free(NULL), provided its fields
 * have not subsequently been modified.
 * @warning The vector must not be used after destruction.
 */

/**
 * @fn result_void_vector_error vector_NAME_resize(vector_NAME *vector)
 * @brief Doubles the vector's allocated capacity.
 *
 * Allocates a buffer with twice the current capacity while
 * preserving existing elements.
 *
 * @param vector Pointer to the vector to resize.
 *
 * @return A result indicating success or one of the following errors:
 * - VECTOR_ERROR_ALLOCATION if memory allocation fails.
 * - VECTOR_ERROR_OVERFLOW if the requested capacity exceeds SIZE_MAX.
 *
 * @pre vector must not be NULL.
 * @pre vector must be a valid, initialized vector.
 *
 * @note Intended for internal use by vector_NAME_push() and
 * vector_NAME_insert().
 * @note On failure, the original allocation and vector state remain
 * unchanged.
 */

/**
 * @fn result_void_vector_error vector_NAME_reserve(vector_NAME *vector, size_t new_capacity)
 * @brief Ensures that the vector has at least the requested capacity.
 *
 * Reallocates the internal buffer if new_capacity exceeds the
 * current capacity. Existing elements are preserved.
 *
 * @param vector Pointer to the vector.
 * @param new_capacity Minimum requested capacity, measured in elements.
 *
 * @return A result indicating success or one of the following errors:
 * - VECTOR_ERROR_ALLOCATION if memory allocation fails.
 * - VECTOR_ERROR_OVERFLOW if the requested allocation size overflows.
 *
 * @pre vector must not be NULL.
 * @pre vector must be a valid, initialized vector.
 *
 * @note If new_capacity is less than or equal to the current capacity,
 * no allocation is performed.
 * @note A successful call does not change the vector's size.
 */

/**
 * @fn result_void_vector_error vector_NAME_pack(vector_NAME *vector)
 * @brief Reduces the allocated capacity to match the vector's size.
 *
 * Reallocates the internal buffer so that capacity equals size.
 * If the vector is empty, its allocation is released entirely.
 *
 * @param vector Pointer to the vector to pack.
 *
 * @return A result indicating success or one of the following errors:
 * - VECTOR_ERROR_ALLOCATION if memory reallocation fails.
 *
 * @pre vector must not be NULL.
 * @pre vector must be a valid, initialized vector.
 *
 * @note A successful call guarantees capacity == size, unless the
 * vector is empty, in which case it is destroyed.
 * @note On allocation failure, the original vector remains unchanged.
 * @note An empty vector must not be used after packing.
 */

/**
 * @fn result_void_vector_error vector_NAME_push(vector_NAME *vector, T element)
 * @brief Appends an element to the end of the vector.
 *
 * Adds element to the vector, increasing its size by one.
 * Automatically doubles the capacity when the buffer is full.
 *
 * @param vector Pointer to the vector.
 * @param element Element to append.
 *
 * @return A result indicating success or one of the following errors:
 * - VECTOR_ERROR_ALLOCATION if growing the vector fails.
 * - VECTOR_ERROR_OVERFLOW if the required capacity exceeds SIZE_MAX.
 *
 * @pre vector must not be NULL.
 * @pre vector must be a valid, initialized vector.
 *
 * @note The element is copied into the vector by value.
 * @note On failure, the vector's size and existing elements remain unchanged.
 */

/**
 * @fn option_NAME vector_NAME_pop(vector_NAME *vector)
 * @brief Removes and retrieves the last element of the vector.
 *
 * Decreases the vector's size by one and returns the previously
 * stored last element.
 *
 * @param vector Pointer to the vector.
 *
 * @return An option containing:
 * - The removed element if the vector is not empty.
 * - OPTION_NONE if the vector is empty.
 *
 * @pre vector must not be NULL.
 * @pre vector must be a valid, initialized vector.
 *
 * @note The allocated capacity is not reduced.
 * @note The returned element is copied by value.
 */

/**
 * @fn option_NAME vector_NAME_get(const vector_NAME *vector, size_t index)
 * @brief Retrieves an element at the specified index.
 *
 * Returns the element stored at index without modifying the vector.
 *
 * @param vector Pointer to the vector.
 * @param index Zero-based index of the element to retrieve.
 *
 * @return An option containing:
 * - The element at index if index is within bounds.
 * - OPTION_NONE if index is out of bounds.
 *
 * @pre vector must not be NULL.
 * @pre vector must be a valid, initialized vector.
 *
 * @note The returned element is copied by value.
 * @note The vector remains unchanged.
 */

/**
 * @fn result_void_vector_error vector_NAME_set(vector_NAME *vector, size_t index, T element)
 * @brief Replaces an element at the specified index.
 *
 * Assigns element to the existing position at index.
 *
 * @param vector Pointer to the vector.
 * @param index Zero-based index of the element to replace.
 * @param element New element value.
 *
 * @return A result indicating success or one of the following errors:
 * - VECTOR_ERROR_INDEX_OOB if index is outside the vector's bounds.
 *
 * @pre vector must not be NULL.
 * @pre vector must be a valid, initialized vector.
 *
 * @note The vector's size and capacity remain unchanged.
 * @note The element is copied by value.
 */

/**
 * @fn result_void_vector_error vector_NAME_insert(vector_NAME *vector, size_t index, T element)
 * @brief Inserts an element at the specified index.
 *
 * Inserts element at index, shifting subsequent elements one position
 * to the right.
 *
 * If index equals the vector's size, the element is appended to the end.
 * Automatically doubles the capacity when the buffer is full.
 *
 * @param vector Pointer to the vector.
 * @param index Zero-based insertion position.
 * @param element Element to insert.
 *
 * @return A result indicating success or one of the following errors:
 * - VECTOR_ERROR_INDEX_OOB if index exceeds the vector's size.
 * - VECTOR_ERROR_ALLOCATION if growing the vector fails.
 * - VECTOR_ERROR_OVERFLOW if the required capacity exceeds SIZE_MAX.
 *
 * @pre vector must not be NULL.
 * @pre vector must be a valid, initialized vector.
 *
 * @note The element is copied into the vector by value.
 * @note On failure, the vector's size and existing elements remain unchanged.
 */

/**
 * @fn option_NAME vector_NAME_remove(vector_NAME *vector, size_t index)
 * @brief Removes and retrieves an element at the specified index.
 *
 * Removes the element at index and shifts subsequent elements one
 * position to the left.
 *
 * @param vector Pointer to the vector.
 * @param index Zero-based index of the element to remove.
 *
 * @return An option containing:
 * - The removed element if index is within bounds.
 * - OPTION_NONE if index is out of bounds.
 *
 * @pre vector must not be NULL.
 * @pre vector must be a valid, initialized vector.
 *
 * @note The allocated capacity is not reduced.
 * @note The returned element is copied by value.
 */

/**
 * @fn void vector_NAME_clear(vector_NAME *vector)
 * @brief Removes all elements from the vector.
 *
 * Sets the vector's size to zero without releasing its allocated memory.
 *
 * @param vector Pointer to the vector.
 *
 * @pre vector must not be NULL.
 * @pre vector must be a valid, initialized vector.
 *
 * @note The vector retains its current capacity.
 * @note Existing element storage is not explicitly zeroed.
 */
#define VECTOR_DEFINE(NAME, T)                                                                                         \
	typedef struct {                                                                                                   \
		T *data;                                                                                                       \
		size_t size;                                                                                                   \
		size_t capacity;                                                                                               \
	} vector_##NAME;                                                                                                   \
                                                                                                                       \
	DEFINE_OPTION(T, NAME)                                                                                             \
	DEFINE_RESULT(vector_##NAME, vector_##NAME, vector_error)                                                          \
                                                                                                                       \
	static inline result_vector_##NAME vector_##NAME##_create(void) {                                                  \
		if (VECTOR_STARTING_CAPACITY > SIZE_MAX / sizeof(T))                                                           \
			return RESULT_ERR(result_vector_##NAME, VECTOR_ERROR_OVERFLOW);                                            \
                                                                                                                       \
		T *data = (T *)malloc(VECTOR_STARTING_CAPACITY * sizeof(T));                                                   \
		if (!data)                                                                                                     \
			return RESULT_ERR(result_vector_##NAME, VECTOR_ERROR_ALLOCATION);                                          \
                                                                                                                       \
		return RESULT_OK(result_vector_##NAME, ((vector_##NAME){data, 0, VECTOR_STARTING_CAPACITY}));                  \
	}                                                                                                                  \
                                                                                                                       \
	static inline void vector_##NAME##_destroy(vector_##NAME *vector) {                                                \
		free(vector->data);                                                                                            \
		vector->data = NULL;                                                                                           \
		vector->size = 0;                                                                                              \
		vector->capacity = 0;                                                                                          \
	}                                                                                                                  \
                                                                                                                       \
	static inline result_void_vector_error vector_##NAME##_resize(vector_##NAME *vector) {                             \
		if (vector->capacity > SIZE_MAX / VECTOR_RESIZE_FACTOR)                                                        \
			return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_OVERFLOW);                                   \
                                                                                                                       \
		size_t new_capacity = vector->capacity * VECTOR_RESIZE_FACTOR;                                                 \
		if (new_capacity > SIZE_MAX / sizeof(T))                                                                       \
			return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_OVERFLOW);                                   \
                                                                                                                       \
		T *data = (T *)realloc(vector->data, new_capacity * sizeof(T));                                                \
		if (!data)                                                                                                     \
			return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_ALLOCATION);                                 \
                                                                                                                       \
		vector->data = data;                                                                                           \
		vector->capacity = new_capacity;                                                                               \
                                                                                                                       \
		return RESULT_VOID_OK(result_void_vector_error);                                                               \
	}                                                                                                                  \
                                                                                                                       \
	static inline result_void_vector_error vector_##NAME##_reserve(vector_##NAME *vector, size_t new_capacity) {       \
		if (new_capacity <= vector->capacity)                                                                          \
			return RESULT_VOID_OK(result_void_vector_error);                                                           \
                                                                                                                       \
		if (new_capacity > SIZE_MAX / sizeof(T))                                                                       \
			return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_OVERFLOW);                                   \
                                                                                                                       \
		T *data = (T *)realloc(vector->data, new_capacity * sizeof(T));                                                \
		if (!data)                                                                                                     \
			return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_ALLOCATION);                                 \
                                                                                                                       \
		vector->data = data;                                                                                           \
		vector->capacity = new_capacity;                                                                               \
                                                                                                                       \
		return RESULT_VOID_OK(result_void_vector_error);                                                               \
	}                                                                                                                  \
                                                                                                                       \
	static inline result_void_vector_error vector_##NAME##_pack(vector_##NAME *vector) {                               \
		if (vector->size == 0) {                                                                                       \
			vector_##NAME##_destroy(vector);                                                                           \
			return RESULT_VOID_OK(result_void_vector_error);                                                           \
		}                                                                                                              \
                                                                                                                       \
		T *data = (T *)realloc(vector->data, vector->size * sizeof(T));                                                \
		if (!data)                                                                                                     \
			return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_ALLOCATION);                                 \
                                                                                                                       \
		vector->data = data;                                                                                           \
		vector->capacity = vector->size;                                                                               \
                                                                                                                       \
		return RESULT_VOID_OK(result_void_vector_error);                                                               \
	}                                                                                                                  \
                                                                                                                       \
	static inline result_void_vector_error vector_##NAME##_push(vector_##NAME *vector, T element) {                    \
		if (vector->capacity <= vector->size) {                                                                        \
			result_void_vector_error err = vector_##NAME##_resize(vector);                                             \
			if (!err.is_ok)                                                                                            \
				return err;                                                                                            \
		}                                                                                                              \
                                                                                                                       \
		vector->data[vector->size++] = element;                                                                        \
		return RESULT_VOID_OK(result_void_vector_error);                                                               \
	}                                                                                                                  \
                                                                                                                       \
	static inline option_##NAME vector_##NAME##_pop(vector_##NAME *vector) {                                           \
		if (vector->size == 0)                                                                                         \
			return OPTION_NONE(option_##NAME);                                                                         \
                                                                                                                       \
		return OPTION_SOME(option_##NAME, vector->data[--vector->size]);                                               \
	}                                                                                                                  \
                                                                                                                       \
	static inline option_##NAME vector_##NAME##_get(const vector_##NAME *vector, size_t index) {                       \
		if (index >= vector->size)                                                                                     \
			return OPTION_NONE(option_##NAME);                                                                         \
                                                                                                                       \
		return OPTION_SOME(option_##NAME, vector->data[index]);                                                        \
	}                                                                                                                  \
                                                                                                                       \
	static inline result_void_vector_error vector_##NAME##_set(vector_##NAME *vector, size_t index, T element) {       \
		if (index >= vector->size)                                                                                     \
			return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_INDEX_OOB);                                  \
                                                                                                                       \
		vector->data[index] = element;                                                                                 \
		return RESULT_VOID_OK(result_void_vector_error);                                                               \
	}                                                                                                                  \
                                                                                                                       \
	static inline result_void_vector_error vector_##NAME##_insert(vector_##NAME *vector, size_t index, T element) {    \
		if (index > vector->size)                                                                                      \
			return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_INDEX_OOB);                                  \
                                                                                                                       \
		if (index == vector->size)                                                                                     \
			return vector_##NAME##_push(vector, element);                                                              \
                                                                                                                       \
		if (vector->capacity <= vector->size) {                                                                        \
			result_void_vector_error err = vector_##NAME##_resize(vector);                                             \
			if (!err.is_ok)                                                                                            \
				return err;                                                                                            \
		}                                                                                                              \
                                                                                                                       \
		memmove(&vector->data[index + 1], &vector->data[index], (vector->size - index) * sizeof(T));                   \
                                                                                                                       \
		vector->data[index] = element;                                                                                 \
		vector->size++;                                                                                                \
                                                                                                                       \
		return RESULT_VOID_OK(result_void_vector_error);                                                               \
	}                                                                                                                  \
                                                                                                                       \
	static inline option_##NAME vector_##NAME##_remove(vector_##NAME *vector, size_t index) {                          \
		if (index >= vector->size)                                                                                     \
			return OPTION_NONE(option_##NAME);                                                                         \
                                                                                                                       \
		if (index == vector->size - 1)                                                                                 \
			return vector_##NAME##_pop(vector);                                                                        \
                                                                                                                       \
		T element = vector->data[index];                                                                               \
		memmove(&vector->data[index], &vector->data[index + 1], (--vector->size - index) * sizeof(T));                 \
                                                                                                                       \
		return OPTION_SOME(option_##NAME, element);                                                                    \
	}                                                                                                                  \
                                                                                                                       \
	static inline void vector_##NAME##_clear(vector_##NAME *vector) {                                                  \
		vector->size = 0;                                                                                              \
	}

#ifdef __cplusplus
}
#endif

#endif
