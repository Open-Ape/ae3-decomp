#include "common.h"
#include "m2c_macros.h"

void func_002565D8(void *);
s32 func_00256A3C(void *);
extern s8 D_0072C798;
extern s32 D_00771530;
extern s32 D_00771550;

void func_0054E030(void *arg0)
{
    s32 mode = M2C_FIELD(arg0, s32 *, 0x5E0);
    switch (mode) {
    case 0:
        if (D_0072C798 == 0) {
            func_002565D8(&D_00771530);
            D_0072C798 = 1;
        }
        if (func_00256A3C(&D_00771530) & 0xFF) {
            M2C_FIELD(arg0, s32 *, 0x5E0) = (s32) (M2C_FIELD(arg0, s32 *, 0x5E0) + 1);
        }
        break;
    case 1:
        if (D_0072C798 == 0) {
            func_002565D8(&D_00771530);
            D_0072C798 = (s8) mode;
        }
        if (D_00771550 != 0) {
            M2C_FIELD(arg0, s32 *, 0x5E0) = 0;
            M2C_FIELD(arg0, s32 *, 0x5E4) = 0x15;
        } else {
            M2C_FIELD(arg0, s32 *, 0x5F0) = mode;
            M2C_FIELD(arg0, s32 *, 0x5E4) = 0xA;
            M2C_FIELD(arg0, s32 *, 0x5E0) = 0;
        }
        break;
    }
}
