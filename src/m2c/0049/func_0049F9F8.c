#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK func_001DDB60();                  /* extern */
s32 func_0028A31C();                                /* extern */
s32 func_0028A508();                     /* extern */
M2C_UNK func_0028A7E8();           /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern void **D_0063D568;
extern M2C_UNK D_006A6018;
extern M2C_UNK D_006A6030;

void func_0049F9F8(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;
    s32 temp_v0_2;
    void **temp_v0;

    M2C_FIELD(arg0, void ***, 0) = (void **)&D_006A6018;
    temp_v0 = M2C_FIELD(*D_0063D568, void **(**)(void **), 0x10)(D_0063D568);
    M2C_FIELD(*temp_v0, void (**)(void **, s32), 4)(temp_v0, M2C_FIELD(arg0, s32 *, 0x38));
    temp_v0_2 = func_0028A31C();
    if (func_0028A508(temp_v0_2, (u8 *)arg0 + 0x10) >= 0) {
        func_0028A7E8(temp_v0_2, M2C_FIELD(arg0, s32 *, 0x38), 0);
    }
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x44);
    if (temp_s0 != NULL) {
        func_001DDB60(temp_s0);
        func_0041A3B0(temp_s0);
        M2C_FIELD(arg0, M2C_UNK ***, 0x44) = NULL;
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A6030;
    func_0041A3B0(arg0);
}
