#include "common.h"
#include "m2c_macros.h"

void func_002465D0();
void func_0031AE0C(void *, f32, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
void *func_00344DA0(void *);
s32 func_00350F54();
void func_003555C4();
extern M2C_UNK D_0070AF70;

void func_0058AB84(void *arg0) {
    u8 sp[0x40] __attribute__((aligned(16)));
    void *temp_s2;

    temp_s2 = M2C_FIELD(arg0, void **, 0x20);
    func_002465D0(M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_s2, void **, 0x2E4), void **, 4), s32 *, 8));
    func_003555C4(M2C_FIELD(arg0, void **, 0x20) + 0x10);
    M2C_FIELD(arg0, _Bool *, 0x19E) = 1;
    func_0031AE0C((sp + 0x30), 1.0f, 1.0f, 16.0f);
    func_00350F54(sp, &D_0070AF70, (sp + 0x30));
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(temp_s2), sp, 0, 0.8f), void **, 0x140), s32 *, 0x40) = 1;
}
