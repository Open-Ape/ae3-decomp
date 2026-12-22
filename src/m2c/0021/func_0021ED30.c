#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800();                   /* extern */
extern M2C_UNK D_00647B80;

void func_0021ED30(void) {
    s32 i;
    M2C_UNK **p;
    M2C_UNK ***slot;

    i = 0;
    do {
        slot = &((M2C_UNK ***)&D_00647B80)[i];
        i++;
        p = func_0041B800(0x28);
        func_0021D3D0(p);
        *slot = p;
    } while (i < 3);
}
