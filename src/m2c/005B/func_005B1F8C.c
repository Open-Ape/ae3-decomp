#include "common.h"
#include "m2c_macros.h"

void func_0031AD24();
void func_0031AE68();
void func_0031AF8C(void *, void *, M2C_UNK, f32);
void * func_00344DA0();
s32 func_00351218();
typedef struct { s32 first, second; } Pair;
extern const Pair D_007135F0;

s32 func_005B1F8C(void *arg0) {
    /* matching device: align the stack copies to quadwords. */
    u8 sp[0x70] __attribute__((aligned(16)));
    u8 *params;
    s32 var_s2;
    void *var_s1;

    M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    var_s1 = arg0;
    var_s2 = M2C_FIELD(arg0, s32 *, 0x20);
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x34), s32 *, 0x58) == 2) {
        int offset = 0x30;
        params = (sp + 0x60);
        M2C_FIELD(sp, s128 *, offset) = M2C_FIELD(arg0, s128 *, 0x40);
        M2C_FIELD(sp, s128 *, 0x40) = M2C_FIELD(arg0, s128 *, 0x50);
        func_0031AD24(params);
        func_0031AE68(sp, (sp + offset), params);
        func_0031AF8C(func_00344DA0(var_s2), sp, 0, 0.2f);
    }
    M2C_FIELD(var_s1, Pair *, 0x2C) = D_007135F0;
    return func_00351218(var_s1);
}
