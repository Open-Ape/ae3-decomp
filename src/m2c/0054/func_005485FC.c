#include "common.h"
#include <string.h>

int func_005485FC(char *p, const char *s, int count) {
    int i;
    char *row = p + 0xC0;
    for (i = 0; i < count; ++i, row += 0x40) {
        if (!strcmp(row + 0x20, s)) return 1;
    }
    return 0;
}
