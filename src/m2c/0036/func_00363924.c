#include "common.h"

extern s32 D_00744CD8;
void func_00362C94(s32);
s32 func_003704E8(s32);
void func_0035D570(s32, s32, s32, s32);

s32 func_00363924(void) {
    s32 i;

    func_00362C94(D_00744CD8);
    for (i = 0; i < 8; i++)
        func_0035D570(func_003704E8(D_00744CD8), 0x4000, i, 0);
    return D_00744CD8;
}
