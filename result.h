#ifndef RESULT_H
#define RESULT_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>

#define DEFINE_RESULT(NAME, V, E)                                                                                      \
	typedef struct {                                                                                                   \
		bool is_ok;                                                                                                    \
		union {                                                                                                        \
			V value;                                                                                                   \
			E error;                                                                                                   \
		} data;                                                                                                        \
	} result_##NAME;

#define DEFINE_RESULT_VOID(NAME, E)                                                                                    \
	typedef struct {                                                                                                   \
		bool is_ok;                                                                                                    \
		E error;                                                                                                       \
	} result_void_##NAME;

#define RESULT_OK(T, VALUE) ((T){.is_ok = true, .data.value = (VALUE)})

#define RESULT_ERR(T, ERROR) ((T){.is_ok = false, .data.error = (ERROR)})

#define RESULT_VOID_OK(T) ((T){.is_ok = true})

#define RESULT_VOID_ERR(T, ERROR) ((T){.is_ok = false, .error = (ERROR)})

#ifdef __cplusplus
}
#endif

#endif
