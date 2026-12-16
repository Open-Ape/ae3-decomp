#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
void func_0035AB88(void *, const void *);
M2C_UNK func_00378100();
void func_003781D0();
void func_0037A6DC(void *, f32);
void func_0037A738(void *, f32);
extern M2C_UNK D_006B61D8;
extern M2C_UNK D_0071B0C8;

void func_00606BAC(void *arg0) {
    /* matching device: align the local storage for quadword accesses. */
    u8 sp[0x30] __attribute__((aligned(16)));
    M2C_UNK **var_s0;
    void *var_s1;

    var_s1 = arg0;
    func_0037A738(arg0 + 0x40, 1.0f);
    var_s0 = M2C_FIELD(M2C_FIELD(var_s1, void **, 0x14), M2C_UNK ***, 0x14);
    func_0037A6DC((sp + 0x20), M2C_FIELD(var_s1, f32 *, 0x40) + 6.0f);
    M2C_FIELD(var_s0, f32 *, 0x650) = M2C_FIELD(sp, f32 *, 0x20);
    if (M2C_FIELD(var_s1, f32 *, 0x40) >= 5.0f) {
        var_s0 = _Znwj(0x40);
        func_0035AB88(sp, &D_0071B0C8);
        func_00378100(var_s0, sp);
        *var_s0 = &D_006B61D8;
        func_003781D0(var_s1, var_s0);
    }
}
