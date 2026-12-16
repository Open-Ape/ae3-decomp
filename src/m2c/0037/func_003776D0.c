#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
M2C_UNK func_0038D2DC();
M2C_UNK func_0038D610();
s32 *func_00542124();
void func_00626C68();
void func_00626C70();
void func_00626D48();
void func_00627128();
extern M2C_UNK D_006999A8;

void *func_003776D0(s32 arg0) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x30] __attribute__((aligned(16)));
    M2C_UNK *var_s2;
    s32 var_s1;
    void *temp_v0;
    void *var_s0;

    var_s1 = arg0;
    temp_v0 = _Znwj(0x1C);
    var_s2 = (void *)(sp + 0x20);
    M2C_FIELD(temp_v0, s32 *, 0) = 0;
    M2C_FIELD(temp_v0, s32 *, 8) = 0;
    var_s0 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
    M2C_FIELD(temp_v0, s32 *, 0xC) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x10) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x14) = 0;
    func_00627128(sp, var_s1, (sp + 0x10));
    func_0038D2DC(var_s0, *func_00542124(&D_006999A8, sp));
    func_0038D610(var_s0, 0xD);
    func_00626D48(M2C_FIELD(sp, s32 *, 0x0) - 0xC, var_s2);
    func_00626C70(var_s2);
    func_00626C68(sp);
    return var_s0;
}
