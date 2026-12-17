#ifndef VECTOR_H
#define VECTOR_H

#ifdef __cplusplus
extern "C" {
#endif

// TODO: remove()

#include "option.h"
#include "result.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#define VECTOR_STARTING_CAPACITY 16
#define VECTOR_RESIZE_FACTOR 2

typedef enum {
	VECTOR_ERROR_ALLOCATION,
	VECTOR_ERROR_OVERFLOW,
	VECTOR_ERROR_INDEX_OOB
} vector_error;

DEFINE_RESULT_VOID(vector_error, vector_error)

typedef struct {
	int *data;
	size_t size;
	size_t capacity;
} vector_int;

DEFINE_RESULT(vector_int, vector_int, vector_error)
DEFINE_OPTION(int, int)

static inline result_vector_int vector_int_create() {
	int *data = (int *)malloc(VECTOR_STARTING_CAPACITY * sizeof(int));
	if (!data)
		return RESULT_ERR(result_vector_int, VECTOR_ERROR_ALLOCATION);

	return RESULT_OK(result_vector_int, ((vector_int){data, 0, VECTOR_STARTING_CAPACITY}));
}

static inline void vector_int_destroy(vector_int *vector) {
	free(vector->data);
	vector->data = NULL;
	vector->size = 0;
	vector->capacity = 0;
}

static inline result_void_vector_error vector_int_resize(vector_int *vector) {
	if (vector->capacity > SIZE_MAX / VECTOR_RESIZE_FACTOR)
		return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_OVERFLOW);

	size_t new_capacity = vector->capacity * VECTOR_RESIZE_FACTOR;
	if (new_capacity > SIZE_MAX / sizeof(int))
		return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_OVERFLOW);

	int *data = (int *)realloc(vector->data, new_capacity * sizeof(int));
	if (!data)
		return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_ALLOCATION);

	vector->data = data;
	vector->capacity = new_capacity;

	return RESULT_VOID_OK(result_void_vector_error);
}

static inline result_void_vector_error vector_int_reserve(vector_int *vector, size_t new_capacity) {
	if (new_capacity <= vector->capacity)
		return RESULT_VOID_OK(result_void_vector_error);

	if (new_capacity > SIZE_MAX / sizeof(int))
		return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_OVERFLOW);

	int *data = (int *)realloc(vector->data, new_capacity * sizeof(int));
	if (!data)
		return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_ALLOCATION);

	vector->data = data;
	vector->capacity = new_capacity;

	return RESULT_VOID_OK(result_void_vector_error);
}

static inline result_void_vector_error vector_int_pack(vector_int *vector) {
	if (vector->size == 0) {
		vector_int_destroy(vector);
		return RESULT_VOID_OK(result_void_vector_error);
	}

	int *data = (int *)realloc(vector->data, vector->size * sizeof(int));
	if (!data)
		return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_ALLOCATION);

	vector->data = data;
	vector->capacity = vector->size;

	return RESULT_VOID_OK(result_void_vector_error);
}

static inline result_void_vector_error vector_int_push(vector_int *vector, int element) {
	if (vector->capacity <= vector->size) {
		result_void_vector_error err = vector_int_resize(vector);
		if (!err.is_ok)
			return err;
	}

	vector->data[vector->size++] = element;

	return RESULT_VOID_OK(result_void_vector_error);
}

static inline option_int vector_int_pop(vector_int *vector) {
	if (vector->size == 0)
		return OPTION_NONE(option_int);

	return OPTION_SOME(option_int, vector->data[--vector->size]);
}

static inline option_int vector_int_get(const vector_int *vector, size_t index) {
	if (index >= vector->size)
		return OPTION_NONE(option_int);

	return OPTION_SOME(option_int, vector->data[index]);
}

static inline result_void_vector_error vector_int_set(vector_int *vector, size_t index, int element) {
	if (index >= vector->size)
		return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_INDEX_OOB);

	vector->data[index] = element;

	return RESULT_VOID_OK(result_void_vector_error);
}

static inline result_void_vector_error vector_int_insert(vector_int *vector, size_t index, int element) {
	if (index > vector->size)
		return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_INDEX_OOB);

	if (index == vector->size)
		return vector_int_push(vector, element);

	if (vector->capacity <= vector->size) {
		result_void_vector_error err = vector_int_resize(vector);
		if (!err.is_ok)
			return err;
	}

	memmove(&vector->data[index + 1], &vector->data[index], (vector->size - index) * sizeof(int));

    vector->data[index] = element;
    vector->size++;

	return RESULT_VOID_OK(result_void_vector_error);
}

static inline void option_int remove(vector_int *vector, size_t index) {
	if (index >= vector->size)
		return OPTION_NONE(option_int);

	if (index == vector->size - 1)
		return vector_int_pop(vector);

	int element = vector->data[index];
	memmove(&vector->data[index], &vector->data[index + 1], (vector->size - index) * sizeof(int));
	vector->size--;

	return OPTION_SOME(option_int, element);
}

static inline void vector_int_clear(vector_int *vector) {
	vector->size = 0;
}

#ifdef __cplusplus
}
#endif

#endif
