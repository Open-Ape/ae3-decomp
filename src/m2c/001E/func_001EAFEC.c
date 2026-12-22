#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK func_004CDF24(void *);                      /* extern */
M2C_UNK func_004CE030(s32);                         /* extern */
M2C_UNK func_004CE074(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_00626C68(M2C_UNK **);                  /* extern */
M2C_UNK func_00626C70(s128 *);                      /* extern */
M2C_UNK func_00626D48(void *, s128 *);              /* extern */

void func_001EAFEC(void *arg0) {
#ifdef VERSION_SCPS_15096
    const int nameOffset = 0x28;
#else
    const int nameOffset = 0x2C;
#endif
    u8 sp[0x10];
    M2C_UNK **var_s2;
    s32 var_s3;
    void *var_s0;
    void *var_s1;

    var_s1 = arg0;
    var_s2 = arg0 + nameOffset;
    var_s3 = arg0 + 0x10;
    var_s0 = M2C_FIELD(arg0, void **, 0);
    if (var_s0 != NULL) {
        func_004CDF24(var_s0);
        func_0041A3B0(var_s0);
    }
    func_00626D48(M2C_FIELD(var_s1, s32 *, nameOffset) - 0xC, sp);
    func_00626C70(sp);
    func_00626C68(var_s2);
    func_004CE074(M2C_FIELD(var_s1, s32 *, 0x10), M2C_FIELD(var_s1, s32 *, 0x14), 0);
    func_004CE030(var_s3);
}
