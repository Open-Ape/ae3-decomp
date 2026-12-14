#include "common.h"
#include <string.h>

int func_0054ED04(char *p, const char *s, int count, int id) {
    int i;
    char *row = p + 0x640;
    for (i = 0; i < count; ++i, row += 0x40) {
        if (!strcmp(row + 0x20, s) && *(int *)(row + 0x10) == id) return 1;
    }
    return 0;
}
