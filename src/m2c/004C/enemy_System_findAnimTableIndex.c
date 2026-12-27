#include "common.h"

#include <string.h>
extern const char *D_0063DC60[];

/* Finds the animation table for an EXDB filename, returning -1 if no filename matches. */
int enemy_System_findAnimTableIndex(void *self, const char *text) {
    int i;
    for (i = 0; i < 42; ++i) {
        if (!strcmp(D_0063DC60[i], text)) return i;
    }
    return -1;
}
