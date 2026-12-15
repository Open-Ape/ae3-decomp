#include "common.h"

typedef struct { void *h0; void *h4; s32 h8; u8 hC; } G;
extern u8 D_00630230[];
extern G D_00630260;
extern u8 D_006B9CE0[];
extern u8 D_006B9CE8[];
void func_00105600(void *);
void func_0044D090(void *);

void func_0010C34C(s32 init, s32 prio) {
    s32 k = prio ^ 0xFFFF;
    if ((k | (init ^ 1)) == 0) {
        func_00105600(D_00630230);
        D_00630260.h0 = D_006B9CE0;
        D_00630260.h8 = 0;
        D_00630260.h4 = D_006B9CE8;
        D_00630260.hC = 1;
    }
    if ((k | init) == 0) {
        func_0044D090(D_00630230);
    }
}
