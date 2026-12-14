#include "common.h"
#include <string.h>

extern const char *D_006B0198[];

void func_0029C438(int *p, const char *s) {
    int i;
    for (i = 0; i < 5; ++i) {
        if (!strcmp(D_006B0198[i], s)) {
            p[2] = i;
            return;
        }
    }
}
