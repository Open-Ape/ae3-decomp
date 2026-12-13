#include "common.h"
#include "m2c_macros.h"
s32 *func_0015DA88(void);
void func_0015DAD0();
void func_0015DAD8();
void func_0015DAE0();
void func_0015DAE8();
unsigned long func_003B11D0(s32, s32, s32, s32, f32);
extern s32 D_00715268;
extern s32 D_00715278;
extern s32 D_00715288;
extern s32 D_00715298;
extern s32 D_007152A0;

void func_0036AA88(void *arg0)
{
    s32 temp_t6;
    s32 var_s2;
    s32 var_t5;
    s64 temp_s0;

    var_s2 = 1;
    func_0015DAE0(func_0015DA88(), -0xE);
    temp_s0 = func_003B11D0(0xFF, 0xFF, 0xFF, 0x80, 1.0f) << 0x20;
    func_0015DAD0(func_0015DA88(), temp_s0 >> 0x20);
    func_0015DAD8(func_0015DA88(), 0x1E, 0x1E);
    func_0015DAE8(func_0015DA88(), &D_00715268);
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x24);
    var_t5 = 1;
    if (temp_t6 == 0) {
        var_t5 = (((s32)M2C_FIELD(arg0, s32 *, 0x14) >> 2) & 7) != 0;
    }
    if (temp_t6 == 1) {
        var_s2 = (((s32)M2C_FIELD(arg0, s32 *, 0x14) >> 2) & 7) != 0;
    }
    if (var_t5 != 0) {
        func_0015DAE8(func_0015DA88(), &D_00715278, M2C_FIELD(arg0, s32 *, 0x18));
    } else {
        func_0015DAE8(func_0015DA88(), &D_007152A0);
    }
    if (var_s2 != 0) {
        func_0015DAE8(func_0015DA88(), &D_00715288, M2C_FIELD(arg0, s32 *, 0x1C));
    } else {
        func_0015DAE8(func_0015DA88(), &D_00715298);
    }
    func_0015DAD8(func_0015DA88(), 0x1E, 0x3C);
}
