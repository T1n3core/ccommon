#ifndef OPTION_H
#define OPTION_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>

#define DEFINE_OPTION(NAME, TYPE) \
typedef struct {                  \
    bool is_present;              \
    TYPE value;                   \
} option_##NAME;

#ifdef __cplusplus
}
#endif

#endif
