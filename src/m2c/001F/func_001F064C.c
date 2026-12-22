#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001E2194(s32, M2C_UNK *);              /* extern */
M2C_UNK func_00626C68(void **);                     /* extern */
M2C_UNK func_00626C70(M2C_UNK *);                   /* extern */
M2C_UNK func_00626D48(void *, M2C_UNK *);           /* extern */
extern M2C_UNK D_006DC4B8;

void func_001F064C(void *arg0) {
    u8 sp[0x10];
    s32 temp_t7;
    void **var_s1;
    void *var_s0;

    var_s0 = arg0;
#ifdef VERSION_SCPS_15096
    var_s1 = arg0 + 0x14;
#else
    var_s1 = arg0 + 0x10;
#endif
    temp_t7 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_t7 != 0) {
        func_001E2194(temp_t7, &D_006DC4B8);
        M2C_FIELD(var_s0, s32 *, 4) = 0;
    }
#ifdef VERSION_SCPS_15096
    func_00626D48(M2C_FIELD(var_s0, s32 *, 0x14) - 0xC, sp);
#else
    func_00626D48(M2C_FIELD(var_s0, s32 *, 0x10) - 0xC, sp);
#endif
    func_00626C70(sp);
    func_00626C68(var_s1);
}
