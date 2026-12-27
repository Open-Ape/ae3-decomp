#include "common.h"
#include <string.h>

/* Tells whether a file with this name and exactly this size in bytes is on the memory card; finds files that were not
 * written completely. */
int mgsSaveScreen_hasFileOfSize(char *p, const char *s, int count, int id) {
    int i;
    char *row = p + 0x640;
    for (i = 0; i < count; ++i, row += 0x40) {
        if (!strcmp(row + 0x20, s) && *(int *)(row + 0x10) == id) return 1;
    }
    return 0;
}
