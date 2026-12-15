#include "common.h"

typedef struct { u8 pad[0xA0]; u64 mask; } S;
s32 func_00402888(s32, s32);

s32 func_003F7780(S *p, s32 n) {
    u64 m = p->mask;
    u64 i;
    u64 one;
    for (i = 0, one = 1; i < 48; i++) {
        if (m & (one << (s32)i)) {
            if (--n < 0) {
                return func_00402888(i, n);
            }
        }
    }
    return 0;
}
