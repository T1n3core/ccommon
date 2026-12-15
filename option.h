#ifndef OPTION_H
#define OPTION_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>

#define DEFINE_OPTION(NAME, T)                                                                                         \
	typedef struct {                                                                                                   \
		bool is_present;                                                                                               \
		T value;                                                                                                       \
	} option_##NAME;

#define OPTION_SOME(T, VALUE) ((T){.is_present = true, .value = VALUE})

#define OPTION_NONE(T) ((T){.is_present = false})

#ifdef __cplusplus
}
#endif

#endif
