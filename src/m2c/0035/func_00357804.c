#include "common.h"
#include "m2c_macros.h"

M2C_UNK strcpy(void *, M2C_UNK *);                  /* extern */
extern M2C_UNK D_00713780;
extern M2C_UNK D_00713790;
extern M2C_UNK D_007137A0;
extern M2C_UNK D_007137B0;
extern M2C_UNK D_007137C0;
extern M2C_UNK D_007137D0;
extern M2C_UNK D_007137E0;

void func_00357804(void *arg0, s32 arg1) {
    register M2C_UNK *var_a1 __asm__("a1");
    void *var_a0;

    switch (arg1) {
    case 1:
        var_a0 = arg0 + 0x1C;
        var_a1 = &D_00713780;
        break;
    case 2:
        var_a0 = arg0 + 0x1C;
        var_a1 = &D_00713790;
        break;
    case 3:
        var_a0 = arg0 + 0x1C;
        var_a1 = &D_007137A0;
        break;
    case 4:
        var_a0 = arg0 + 0x1C;
        var_a1 = &D_007137B0;
        break;
    case 5:
        var_a0 = arg0 + 0x1C;
        var_a1 = &D_007137C0;
        break;
    case 6:
        var_a0 = arg0 + 0x1C;
        var_a1 = &D_007137D0;
        break;
    default:
        var_a0 = arg0 + 0x1C;
        var_a1 = &D_007137E0;
        break;
    }
    strcpy(var_a0, var_a1);
    M2C_FIELD(arg0, s32 *, 0x11C) = (s32) (M2C_FIELD(arg0, s32 *, 0x11C) + 1);
}
