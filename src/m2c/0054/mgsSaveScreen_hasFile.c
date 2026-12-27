#include "common.h"
#include <string.h>

/* Tells whether a file with this name is in the list that was read from the memory card. */
int mgsSaveScreen_hasFile(char *p, const char *s, int count) {
    int i;
    char *row = p + 0x640;
    for (i = 0; i < count; ++i, row += 0x40) {
        if (!strcmp(row + 0x20, s)) return 1;
    }
    return 0;
}
