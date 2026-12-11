#ifndef RESULT_H
#define RESULT_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>

#define DEFINE_RESULT(NAME, VALUE_TYPE, ERROR_TYPE) \
typedef struct {                                    \
    bool is_ok;                                     \
    union data {                                    \
        VALUE_TYPE value;                           \
        ERROR_TYPE error;                           \
    };                                              \
} result_##NAME;

#define DEFINE_RESULT_VOID(NAME, ERROR_TYPE) \
typedef struct {                             \
    bool is_ok;                              \
    ERROR_TYPE error;                        \
} result_void_##NAME;

#ifdef __cplusplus
}
#endif

#endif