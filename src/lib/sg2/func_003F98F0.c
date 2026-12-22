#include "common.h"

s32 func_00403408(void);
s32 func_003F6250(s32, void (*)(void));
void func_003F8B98(void);
extern s32 D_00746FB0[48];
s32 D_0072C614;
s32 D_0072C61C;
s32 D_0072C620;

s32 func_003F98F0(void) {
    s32 i;
    s32 v;

    for (i = 0; i < 48; i++) {
        D_00746FB0[i] = 0;
    }
    v = func_00403408();
    D_0072C61C = v;
    D_0072C620 = 1;
    D_0072C614 = v;
    func_003F6250(2, func_003F8B98);
    return 0;
}
