#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF084(void *, s32);                 /* extern */
M2C_UNK func_001F23F0(s32, M2C_UNK);                /* extern */
M2C_UNK func_001F24D4(void *);                      /* extern */
s32 func_001F273C(void *);                          /* extern */
s32 func_003705AC();                                /* extern */
extern M2C_UNK D_006B3FB0;

void func_0036B03C(void *arg0) {
    void *temp_s1;

    temp_s1 = arg0 + 0x18;
    func_001EF084(arg0, func_003705AC());
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B3FB0;
    func_001F24D4(temp_s1);
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    func_001F23F0(func_001F273C(temp_s1), 3);
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
}
