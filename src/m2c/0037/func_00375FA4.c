#include "common.h"
#include "m2c_macros.h"

void *_Znwj(u32);
void func_005D9578();
void func_005D95C4();
void func_005D9648();
void func_005D9658();
extern M2C_UNK D_006B4F20;

void func_00375FA4(void *arg0) {
    /* matching device: preserve the alignment of the local temporary area. */
    u8 sp[0x30] __attribute__((aligned(16)));
    M2C_UNK *var_s1;
    void *temp_v0;
    void *var_s0;
    void *var_s2;

    var_s2 = arg0;
    M2C_FIELD(var_s2, M2C_UNK **, 0) = &D_006B4F20;
    temp_v0 = _Znwj(0x18);
    var_s1 = (void *)(sp + 0x10);
    M2C_FIELD(sp, s8 *, 0x20) = 0;
    var_s0 = temp_v0;
    func_005D9578(temp_v0, (sp + 0x20), sp);
    func_005D95C4(sp);
    func_005D9648(var_s0 + 0xC, var_s1);
    func_005D9658(var_s1);
    M2C_FIELD(var_s2, void **, 4) = var_s0;
}
