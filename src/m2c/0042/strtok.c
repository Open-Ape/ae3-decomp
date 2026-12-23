#include "common.h"

char *func_0042E428();
extern void *D_006A1300;

/* strtok: strtok_r with the place kept in the C library state. */
char *strtok(char *a0, const char *a1) {
    return func_0042E428(a0, a1, (u8 *)D_006A1300 + 0x5C);
}
