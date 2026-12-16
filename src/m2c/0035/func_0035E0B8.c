#include "common.h"
#include "m2c_macros.h"

_Bool func_001DA880();
u8 func_001DB498();
_Bool func_001DB798();
s32 func_00252DB0(void *, s32);
void **func_00252E1C(void);
s32 func_003F76A0();
void func_0049A688(void *);
extern s8 D_0072C7A0;
extern M2C_UNK D_00771798;

u8 func_0035E0B8(void *arg0) {
    s32 temp_s2;

    if (M2C_FIELD(arg0, s32 *, 0) == 9) {
        if (func_003F76A0(arg0 + 0x90) == 0) {
            M2C_FIELD(arg0, s32 *, 0) = 0xA;
            temp_s2 = func_00252DB0(func_00252E1C(), M2C_FIELD(arg0, s32 *, 4));
            if (D_0072C7A0 == 0) {
                func_0049A688(&D_00771798);
                D_0072C7A0 = 1;
            }
            func_001DB498(&D_00771798, arg0 + 8, temp_s2, 1);
            func_001DA880(&D_00771798, M2C_FIELD(arg0, s32 *, 8), 1, 0);
            func_001DB798(&D_00771798, M2C_FIELD(arg0, s32 *, 8));
            return 1;
        }
    }
    return 0;
}
