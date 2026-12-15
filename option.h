#ifndef OPTION_H
#define OPTION_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>

#define DEFINE_OPTION(NAME, TYPE)                                                                                      \
	typedef struct {                                                                                                   \
		bool is_present;                                                                                               \
		TYPE value;                                                                                                    \
	} option_##NAME;

#define OPTION_SOME(TYPE, VALUE) ((TYPE){.is_present = true, .value = VALUE})

#define OPTION_NONE(TYPE) ((TYPE){.is_present = false})

#ifdef __cplusplus
}
#endif

#endif
