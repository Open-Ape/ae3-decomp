#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0049C148(void *);                      /* extern */
M2C_UNK func_004A0410(void *);                      /* extern */
M2C_UNK func_00626C70(void *);                      /* extern */
M2C_UNK func_00626D48(s32, void *);                 /* extern */
M2C_UNK func_006271F8(void *);                      /* extern */
extern M2C_UNK D_006AD860;
extern M2C_UNK (*D_006B3D98)(M2C_UNK **, M2C_UNK);

void func_005B4348(void *arg0) {
    u8 sp[0x10];
    void *var_s0;
    void *var_s1;

    var_s0 = arg0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006AD860;
    var_s1 = var_s0 + 4;
    func_006271F8(arg0 + 0x18);
    func_006271F8(var_s0 + 0x14);
    func_004A0410(var_s0 + 8);
    func_00626D48(M2C_FIELD(var_s0, s32 *, 4) - 0xC, sp);
    func_00626C70(sp);
    func_0049C148(var_s1);
}
