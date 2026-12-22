#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3D8(s32);                         /* extern */
extern s32 D_00649434;
extern s32 D_00649438;

void func_00253AE8(void) {
    if (D_00649434 != 0) {
        func_0041A3D8(D_00649434);
    }
    if (D_00649438 != 0) {
        func_0041A3D8(D_00649438);
    }
    D_00649434 = 0;
    D_00649438 = 0;
}
