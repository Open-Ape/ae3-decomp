#include "common.h"
#include <string.h>

int func_003A8240(u8 *p, const char *s) {
    int i;
    int count = *(u16 *)(p + 0x16);
    for (i = 0; i < count; ++i) {
        if (!strcmp(s, (*(char ***)(p + 0x1C))[i])) return i;
    }
    return -1;
}
