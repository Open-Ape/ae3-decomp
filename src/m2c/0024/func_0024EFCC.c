#include "common.h"

typedef struct { s32 a; s32 b; s32 c; } E24EFCC;
s32 func_0024EFCC(u8 *arg0, s32 arg1) {
    s32 i;
    s32 n = *(s32 *)(arg0 + 0x10);

    for (i = 0; i < n; i++) {
        if ((*(E24EFCC **)(arg0 + 0x34))[i].a == arg1) {
            return i;
        }
    }
    return -1;
}
