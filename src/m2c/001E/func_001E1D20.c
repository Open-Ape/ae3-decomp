#include "common.h"
#include "m2c_macros.h"

s32 **func_0041B800();                       /* extern */
M2C_UNK func_004C7480();             /* extern */
M2C_UNK func_004C8C6C();                      /* extern */

#ifdef VERSION_SCPS_15096
/* a new, empty std::vector; the later versions create a std::deque */
void func_001E1D20(s32 ***arg0) {
    /* matching device: stack space of the constructor's allocator argument; nothing uses it. */
    u8 localArea[16];
    s32 **v = func_0041B800(0xC);

    v[0] = NULL; /* begin */
    v[1] = NULL; /* end */
    v[2] = NULL; /* end of storage */
    *arg0 = v;
}
#else
void func_001E1D20(s32 ***arg0) {
    /* matching device: stack space of the constructor's allocator argument; nothing uses it. */
    u8 localArea[16];
    s32 ***var_s0;
    s32 **temp_v0;
    s32 **var_s1;

    var_s0 = arg0;
    temp_v0 = func_0041B800(0x28);
    M2C_FIELD(temp_v0, s32 **, 0) = NULL;
    var_s1 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
    M2C_FIELD(temp_v0, s32 *, 8) = 0;
    M2C_FIELD(temp_v0, s32 *, 0xC) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x10) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x14) = 0;
    func_004C8C6C((u8 *)temp_v0 + 0x18);
    func_004C7480(var_s1, 0);
    *var_s0 = var_s1;
    return;
}
#endif
