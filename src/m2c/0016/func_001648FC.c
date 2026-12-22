#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(void *, s32))(M2C_UNK);       /* extern */
s32 func_0015FA30();                       /* extern */
M2C_UNK func_001637C4();      /* extern */
M2C_UNK *func_0041B800();                    /* extern */
M2C_UNK func_00441F40();                      /* extern */
M2C_UNK func_0049E988();                   /* extern */
M2C_UNK *func_001657F8();                   /* static */
extern void **(***D_0063D564)(M2C_UNK);
extern M2C_UNK *D_0063D56C;
extern s32 D_0063D57C;
extern s32 D_0063D580;
extern M2C_UNK *D_0063D58C;

void func_001648FC(M2C_UNK *arg0) {
    u8 sp[0x50];
    M2C_UNK *temp_s0;
    M2C_UNK *temp_v0;

    temp_v0 = func_0041B800(4);
    func_0049E988(temp_v0);
    *arg0 = temp_v0;
    temp_s0 = func_001657F8(0x140);
    func_00441F40(sp);
    func_001637C4(temp_s0, func_0015FA30(D_0063D56C), sp);
    D_0063D58C = temp_s0;
    D_0063D57C = 0;
    D_0063D580 = 0;
}
