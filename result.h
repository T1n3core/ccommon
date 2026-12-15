#ifndef RESULT_H
#define RESULT_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>

#define DEFINE_RESULT(NAME, VALUE_TYPE, ERROR_TYPE)                                                                    \
	typedef struct {                                                                                                   \
		bool is_ok;                                                                                                    \
		union {                                                                                                        \
			VALUE_TYPE value;                                                                                          \
			ERROR_TYPE error;                                                                                          \
		} data;                                                                                                        \
	} result_##NAME;

#define DEFINE_RESULT_VOID(NAME, ERROR_TYPE)                                                                           \
	typedef struct {                                                                                                   \
		bool is_ok;                                                                                                    \
		ERROR_TYPE error;                                                                                              \
	} result_void_##NAME;

#define RESULT_OK(TYPE, VALUE) ((TYPE){.is_ok = true, .data.value = (VALUE)})

#define RESULT_ERR(TYPE, ERROR) ((TYPE){.is_ok = false, .data.error = (ERROR)})

#define RESULT_VOID_OK(TYPE) ((TYPE){.is_ok = true})

#define RESULT_VOID_ERR(TYPE, ERROR) ((TYPE){.is_ok = false, .error = (ERROR)})

#ifdef __cplusplus
}
#endif

#endif
