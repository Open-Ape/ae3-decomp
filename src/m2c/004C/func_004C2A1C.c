#include "common.h"

#include <string.h>
extern const char *D_0063DC60[];

int func_004C2A1C(void *self, const char *text) {
    int i;
    for (i = 0; i < 42; ++i) {
        if (!strcmp(D_0063DC60[i], text)) return i;
    }
    return -1;
}
