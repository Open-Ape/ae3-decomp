#include "common.h"

extern char *D_006496D8;
extern char D_006ECA00[];
s32 strncmp(const char *, const char *, s32);

s32 func_00266FC0(void) {
    s32 r;
    if (D_006496D8 != NULL && strncmp(D_006496D8, D_006ECA00, 4) == 0) {
        r = 0;
    } else {
        r = 1;
    }
    return r;
}
