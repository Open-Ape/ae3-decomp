#include "common.h"

typedef struct { s32 h0; s32 h4; s32 h8; s32 hC; u8 pad[0x10]; } E;
extern E D_0062FEE0[];

E *func_001044FC(s32 a, s32 b, s32 c, s32 d) {
    u32 i;
    for (i = 0; i < 24; i++) {
        E *e = &D_0062FEE0[i];
        if (e->h8 == a && e->hC == b && e->h0 == c && e->h4 == d) {
            return e;
        }
    }
    return NULL;
}
