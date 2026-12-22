#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001ECE70();                   /* extern */
M2C_UNK func_001EF33C();                   /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
M2C_UNK func_0046327C();           /* extern */
M2C_UNK func_004632AC();                    /* extern */
extern M2C_UNK D_006AD570;

void func_001E31DC(M2C_UNK *arg0) {
#ifdef VERSION_SCPS_15096
    enum { vectorOffset = 0xD4, resourceOffset = 0x118 };
#else
    enum { vectorOffset = 0xB4, resourceOffset = 0xF8 };
#endif
    M2C_UNK *temp_s0;
    s32 temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AD570;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, resourceOffset);
    if (temp_s0 != NULL) {
        func_001ECE70(temp_s0);
        func_0041A3B0(temp_s0);
        M2C_FIELD(arg0, M2C_UNK **, resourceOffset) = NULL;
    }
    func_0046327C(M2C_FIELD(arg0, s32 *, vectorOffset), M2C_FIELD(arg0, s32 *, vectorOffset + 4), 0);
    temp_t7 = M2C_FIELD(arg0, s32 *, vectorOffset);
    func_004632AC(temp_t7, (s32) (M2C_FIELD(arg0, s32 *, vectorOffset + 8) - temp_t7) >> 4);
    func_001EF33C(arg0);
    func_0041A3B0(arg0);
}
