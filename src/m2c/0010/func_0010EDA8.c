#include "common.h"
#include <string.h>
extern char D_006BA3E0[];
typedef struct { char *name, *a, *b; int data; } Row;
const char *func_0010EDA8(u8 *p, const char *s) {
    int i;
    for (i = 0; i < *(int *)(p + 0x1D8); ++i) {
        if (!strcmp((*(Row **)(p + 0x1D4))[i].name, s)) {
            return (*(Row **)(p + 0x1D4))[i].a;
        }
    }
    return D_006BA3E0;
}
