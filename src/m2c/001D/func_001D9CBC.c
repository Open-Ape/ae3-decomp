#include "common.h"

typedef struct {
    char *name;
    s32 a;
    s32 b;
} Entry;

extern s32 D_0063F6F4;
extern Entry D_0063F6F8[];

char *strchr(const char *, s32);
s32 strcmp(const char *, const char *);
s32 sceSifLoadModule(const char *, s32, s32);
s32 func_001D9B70(s32, s32, s32, s32);

s32 func_001D9CBC(const char *s, s32 a1, s32 a2) {
    s32 ret = -1;
    s32 i;
    if (strchr(s, ':')) {
        ret = sceSifLoadModule(s, a1, a2);
    } else {
        for (i = 0; i < D_0063F6F4; i++) {
            Entry *e = &D_0063F6F8[i];
            if (strcmp(s, e->name) == 0) {
                ret = func_001D9B70(e->a, e->b, a1, a2);
                break;
            }
        }
    }
    return ret;
}
