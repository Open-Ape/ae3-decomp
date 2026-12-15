#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8; } E_24F194;
typedef struct { u8 pad[0x10]; s32 f10; u8 pad2[0x20]; E_24F194 *f34; } S_24F194;

s32 func_0024F194(S_24F194 *p) {
    s32 n = 0;
    s32 i;
    for (i = 0; i < p->f10; i++) {
        E_24F194 *e = &p->f34[i];
        if (e->f8 != 0) {
            n++;
        }
    }
    return n;
}
