#include "common.h"
#include "m2c_macros.h"
void *func_003327B0();
extern s32 D_006499AC;
extern M2C_UNK D_00712340;
extern s8 D_00742270;
extern M2C_UNK D_00742280;

M2C_UNK *func_0034A890(void) {
    u8 sp[0x20] __attribute__((aligned(16)));
    M2C_UNK *var_s0;
    M2C_UNK *var_s1;

    if (D_00742270 == 0) {
        D_00742270 = 1;
    }
    var_s0 = &D_00742280;
    func_003327B0(sp, &D_00712340);
    var_s1 = &D_00742280;
    M2C_FIELD(&D_00742280, s128 *, 0) = M2C_FIELD(sp, s128 *, 0x0);
    s32 index = D_006499AC;
    /* matching device: load the full index before the byte conversion. */
    __asm__("" : "+r"(index));
    M2C_FIELD(&D_00742280, s8 *, 9) = (s8)(index + 0x31);
    M2C_FIELD(var_s1, s128 *, 0x10) = M2C_FIELD(sp, s128 *, 0x10);
    return var_s1;
}
