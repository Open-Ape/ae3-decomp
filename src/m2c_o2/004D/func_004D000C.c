#include "common.h"
#include "m2c_macros.h"
void _ZdlPv(s32);
void func_004D0130();
void *func_004D0154();
void func_004D0194();
void func_004D01C8();

void func_004D000C(void *arg0) {
    u8 sp[0x40] __attribute__((aligned(16)));
    void *var_s0;
    M2C_UNK *var_s2;
    s32 *temp_t6;
    s32 *var_t4;
    void *var_s1;

    var_s1 = arg0;
    temp_t6 = M2C_FIELD(arg0, s32 **, 0x18);
    var_s2 = arg0 + 0x18;
    if (temp_t6 != M2C_FIELD(arg0, s32 **, 8)) {
        var_t4 = temp_t6;
        do {
            M2C_FIELD(sp, s32 **, 0x0) = var_t4;
            M2C_FIELD(sp, s32 *, 0x4) = M2C_FIELD(var_s1, s32 *, 0x1C);
            M2C_FIELD(sp, s32 *, 0x8) = M2C_FIELD(var_s1, s32 *, 0x20);
            M2C_FIELD(sp, s32 *, 0xC) = M2C_FIELD(var_s1, s32 *, 0x24);
            func_004D0154(sp);
            _ZdlPv(*M2C_FIELD(sp, s32 **, 0x0));
            func_004D0194(var_s1);
            var_t4 = M2C_FIELD(var_s1, s32 **, 0x18);
        } while (var_t4 != M2C_FIELD(var_s1, s32 **, 8));
    }
    func_004D0130(sp, var_s1 + 8);
    var_s0 = (sp + 0x10);
    func_004D0130(var_s0, var_s2);
    func_004D0130((sp + 0x20), sp);
    func_004D0130((sp + 0x30), var_s0);
    func_004D01C8(var_s1);
}
