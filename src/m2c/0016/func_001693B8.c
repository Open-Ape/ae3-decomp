#include "common.h"
#include "m2c_macros.h"
typedef struct Mgr Mgr;
void _ZdlPv(void *);
void *_Znwj(u32);
void **func_001DD6B0(void);
void func_001DD930(void *, const char *, void **, u8);
void func_001DDB60(void *);
s32 *func_0028A31C(void);
s32 func_0028A3D0(Mgr **, const char *, s32, s32);
void func_0028A41C(s32 ***);
s32 func_0028A508(s32 *, const char *);
extern void **D_0063D568;

s32 func_001693B8(void *arg0, const char *arg1, const char *arg2) {
    s32 (***temp_v0_2)(void *, s32);
    s32 (***temp_v0_5)(void *, s32);
    s32 *temp_s0;
    s32 temp_v0;
    s32 *temp_v0_3;
    s32 temp_v0_4;
    s32 var_v0;

    temp_v0 = func_0028A508(func_0028A31C(), arg2);
    if (temp_v0 >= 0) {
        M2C_FIELD(arg0, s32 *, 0x38) = temp_v0;
        M2C_FIELD(arg0, s32 **, 0x44) = NULL;
        temp_v0_2 = M2C_FIELD(*D_0063D568, s32 (***(**)(void **))(void *, s32), 0x10)(D_0063D568);
        M2C_FIELD(arg0, s32 *, 0x3C) = (**temp_v0_2)(temp_v0_2, temp_v0);
        goto block_2;
    }
    temp_s0 = _Znwj(0xC);
    func_001DD930(temp_s0, arg1, func_001DD6B0(), 0);
    M2C_FIELD(arg0, s32 **, 0x44) = temp_s0;
    if (*temp_s0 == 0) {
        func_001DDB60(temp_s0);
        _ZdlPv(temp_s0);
        M2C_FIELD(arg0, s32 **, 0x44) = NULL;
        var_v0 = 0x8000;
    } else {
        temp_v0_3 = func_0028A31C();
        temp_v0_4 = func_0028A3D0((Mgr **)temp_v0_3, arg2, *M2C_FIELD(arg0, s32 **, 0x44), 0);
        M2C_FIELD(arg0, s32 *, 0x38) = temp_v0_4;
        temp_v0_5 = M2C_FIELD(*D_0063D568, s32 (***(**)(void **))(void *, s32), 0x10)(D_0063D568);
        M2C_FIELD(arg0, s32 *, 0x3C) = (**temp_v0_5)(temp_v0_5, temp_v0_4);
        func_0028A41C((s32 ***)temp_v0_3);
block_2:
        var_v0 = 0;
    }
    return var_v0;
}
