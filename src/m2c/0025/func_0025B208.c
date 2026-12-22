#include "common.h"

typedef struct {
    u8 pad[0x40];
    s32 cur;
    s32 idx[8];
    s32 b[8][8];
    s32 c[8][8];
} S25B208;
void func_0025B208(S25B208 *arg0, s32 arg1, s32 arg2) {
    s32 t = arg0->cur;
    if (arg2 != 0) {
        arg2 = arg2 + 1;
    }
    if (++arg0->idx[t] == 8) {
        arg0->idx[t] = 0;
    }
    arg0->b[t][arg0->idx[t]] = arg1;
    arg0->c[t][arg0->idx[t]] = arg2;
}
