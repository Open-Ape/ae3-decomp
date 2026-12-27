#include "common.h"

char *strtok_r();
extern void *_impure_ptr;

/* strtok: strtok_r with the place kept in the C library state. */
char *strtok(char *a0, const char *a1) {
    return strtok_r(a0, a1, (u8 *)_impure_ptr + 0x5C);
}
