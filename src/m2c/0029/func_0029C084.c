#include "common.h"

extern char *D_006924E8[];
extern char D_006F25F0[], D_006F25E0[];
s32 strncmp(const char *, const char *, s32);
s32 strcmp(const char *, const char *);

s32 func_0029C084(u32 i) {
    char **e;
    s32 r;
    if (i >= 27) {
        return 0;
    }
    e = &D_006924E8[i];
    r = 0;
    if (strncmp(*e, D_006F25F0, 4) == 0 || strcmp(*e, D_006F25E0) == 0) {
        r = 1;
    }
    return r;
}
