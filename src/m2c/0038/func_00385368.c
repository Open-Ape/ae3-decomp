#include "common.h"
#include "m2c_macros.h"
void Octaword_fromText(void *, void *);
M2C_UNK func_003713F8();
void func_00371424();
void *func_006175C4(void *);
extern s32 *D_00699A0C;

void func_00385368(M2C_UNK *arg0, s32 arg1) {
    /* matching device: align the local storage for quadword accesses. */
    u8 sp[0x30] __attribute__((aligned(16)));
    M2C_UNK *var_s3;
    u8 flag;
    void *var_s0;
    void *var_s1;

    var_s3 = arg0;
    flag = arg1 & 0xFF;
    var_s1 = func_006175C4((void *)*D_00699A0C);
    Octaword_fromText(sp, var_s3);
    func_003713F8(var_s1, sp);
    M2C_FIELD(sp, u8 *, 0x20) = flag;
    var_s0 = func_006175C4((void *)*D_00699A0C);
    Octaword_fromText(sp, var_s3);
    int value = M2C_FIELD(sp, u8 *, 0x20);
    func_00371424(var_s0, sp, (value & 1));
}
