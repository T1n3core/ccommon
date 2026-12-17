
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

#define DEFINE_VECTOR(NAME, T) \
    typedef struct { \
        T *data; \
        size_t size; \
        size_t capacity; \
    } vector_##NAME; \
    \
    DEFINE_OPTION(T, NAME) \
    DEFINE_RESULT(vector_##NAME, vector_##NAME, vector_error) \
    \
    static inline result_vector_##NAME vector_##NAME##_create(void) { \
        if (VECTOR_STARTING_CAPACITY > SIZE_MAX / sizeof(T)) \
            return RESULT_ERR(result_vector_##NAME, VECTOR_ERROR_OVERFLOW); \
        \
        T *data = (T *)malloc(VECTOR_STARTING_CAPACITY * sizeof(T)); \
        if (!data) \
            return RESULT_ERR(result_vector_##NAME, VECTOR_ERROR_ALLOCATION); \
        \
        return RESULT_OK(result_vector_##NAME, \
            ((vector_##NAME){data, 0, VECTOR_STARTING_CAPACITY})); \
    } \
    \
    static inline void vector_##NAME##_destroy(vector_##NAME *vector) { \
        free(vector->data); \
        vector->data = NULL; \
        vector->size = 0; \
        vector->capacity = 0; \
    } \
    \
    static inline result_void_vector_error vector_##NAME##_resize(vector_##NAME *vector) { \
        if (vector->capacity > SIZE_MAX / VECTOR_RESIZE_FACTOR) \
            return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_OVERFLOW); \
        \
        size_t new_capacity = vector->capacity * VECTOR_RESIZE_FACTOR; \
        if (new_capacity > SIZE_MAX / sizeof(T)) \
            return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_OVERFLOW); \
        \
        T *data = (T *)realloc(vector->data, new_capacity * sizeof(T)); \
        if (!data) \
            return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_ALLOCATION); \
        \
        vector->data = data; \
        vector->capacity = new_capacity; \
        \
        return RESULT_VOID_OK(result_void_vector_error); \
    } \
    \
    static inline result_void_vector_error vector_##NAME##_reserve(vector_##NAME *vector, size_t new_capacity) { \
        if (new_capacity <= vector->capacity) \
            return RESULT_VOID_OK(result_void_vector_error); \
        \
        if (new_capacity > SIZE_MAX / sizeof(T)) \
            return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_OVERFLOW); \
        \
        T *data = (T *)realloc(vector->data, new_capacity * sizeof(T)); \
        if (!data) \
            return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_ALLOCATION); \
        \
        vector->data = data; \
        vector->capacity = new_capacity; \
        \
        return RESULT_VOID_OK(result_void_vector_error); \
    } \
    \
    static inline result_void_vector_error vector_##NAME##_pack(vector_##NAME *vector) { \
        if (vector->size == 0) { \
            vector_##NAME##_destroy(vector); \
            return RESULT_VOID_OK(result_void_vector_error); \
        } \
        \
        T *data = (T *)realloc(vector->data, vector->size * sizeof(T)); \
        if (!data) \
            return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_ALLOCATION); \
        \
        vector->data = data; \
        vector->capacity = vector->size; \
        \
        return RESULT_VOID_OK(result_void_vector_error); \
    } \
    \
    static inline result_void_vector_error vector_##NAME##_push(vector_##NAME *vector, T element) { \
        if (vector->capacity <= vector->size) { \
            result_void_vector_error err = vector_##NAME##_resize(vector); \
            if (!err.is_ok) \
                return err; \
        } \
        \
        vector->data[vector->size++] = element; \
        return RESULT_VOID_OK(result_void_vector_error); \
    } \
    \
    static inline option_##NAME vector_##NAME##_pop(vector_##NAME *vector) { \
        if (vector->size == 0) \
            return OPTION_NONE(option_##NAME); \
        \
        return OPTION_SOME(option_##NAME, vector->data[--vector->size]); \
    } \
    \
    static inline option_##NAME vector_##NAME##_get(const vector_##NAME *vector, size_t index) { \
        if (index >= vector->size) \
            return OPTION_NONE(option_##NAME); \
        \
        return OPTION_SOME(option_##NAME, vector->data[index]); \
    } \
    \
    static inline result_void_vector_error vector_##NAME##_set(vector_##NAME *vector, size_t index, T element) { \
        if (index >= vector->size) \
            return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_INDEX_OOB); \
        \
        vector->data[index] = element; \
        return RESULT_VOID_OK(result_void_vector_error); \
    } \
    \
    static inline result_void_vector_error vector_##NAME##_insert(vector_##NAME *vector, size_t index, T element) { \
        if (index > vector->size) \
            return RESULT_VOID_ERR(result_void_vector_error, VECTOR_ERROR_INDEX_OOB); \
        \
        if (index == vector->size) \
            return vector_##NAME##_push(vector, element); \
        \
        if (vector->capacity <= vector->size) { \
            result_void_vector_error err = vector_##NAME##_resize(vector); \
            if (!err.is_ok) \
                return err; \
        } \
        \
        memmove(&vector->data[index + 1], &vector->data[index], \
            (vector->size - index) * sizeof(T)); \
        \
        vector->data[index] = element; \
        vector->size++; \
        \
        return RESULT_VOID_OK(result_void_vector_error); \
    } \
    \
    static inline option_##NAME vector_##NAME##_remove(vector_##NAME *vector, size_t index) { \
        if (index >= vector->size) \
            return OPTION_NONE(option_##NAME); \
        \
        if (index == vector->size - 1) \
            return vector_##NAME##_pop(vector); \
        \
        T element = vector->data[index]; \
        memmove(&vector->data[index], &vector->data[index + 1], \
            (--vector->size - index) * sizeof(T)); \
        \
        return OPTION_SOME(option_##NAME, element); \
    } \
    \
    static inline void vector_##NAME##_clear(vector_##NAME *vector) { \
        vector->size = 0; \
    }

#ifdef __cplusplus
}
#endif

#endif
