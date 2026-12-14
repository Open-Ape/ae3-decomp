#include "common.h"
#include <string.h>

int func_0010EE38(u8 *p, const char *s) {
    int i;
    for (i = 0; i < *(int *)(p + 0x1D8); ++i) {
        if (!strcmp(*(char **)(*(u8 **)(p + 0x1D4) + i * 16), s)) return i;
    }
    return -1;
}
