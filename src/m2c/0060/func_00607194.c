#include "common.h"

int func_00607194(void *self, int *p, int n, int key) {
    int i;
    for (i = 0; i < n; ++i)
        if (*p++ == key)
            return 1;
    return 0;
}
