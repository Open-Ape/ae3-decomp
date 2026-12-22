#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0037B4E8(void *);                      /* extern */
M2C_UNK func_0037D6B8(void *);                      /* extern */
M2C_UNK func_00385258(s128 *);                      /* extern */
M2C_UNK func_0041A3B0(s128 *);                      /* extern */
M2C_UNK func_00626C68(s32);                         /* extern */
M2C_UNK func_00626C70(void *);                      /* extern */
M2C_UNK func_00626D48(s32, void *);                 /* extern */

void func_005ED958(void *arg0) {
    u8 sp[0x10];
    s128 *var_s0;
    s32 var_s2;
    void *var_s1;

    var_s1 = arg0;
    var_s2 = arg0 + 0x1AC;
    var_s0 = M2C_FIELD(arg0, s128 **, 0x1B4);
    if (var_s0 != NULL) {
        func_00385258(var_s0);
        func_0041A3B0(var_s0);
        M2C_FIELD(var_s1, s128 **, 0x1B4) = NULL;
    }
    func_00626D48(M2C_FIELD(var_s1, s32 *, 0x1AC) - 0xC, sp);
    func_00626C70(sp);
    func_00626C68(var_s2);
    func_0037B4E8(var_s1 + 0x1A8);
    func_0037D6B8(var_s1 + 0x1A0);
}
