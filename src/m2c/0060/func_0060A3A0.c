#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_00378100();           /* extern */
M2C_UNK func_003781D0();           /* extern */
M2C_UNK func_0037A6DC(void *, f32); /* extern */
M2C_UNK *func_0041B800();              /* extern */
extern M2C_UNK (*D_006B67F8)(void *, s128 *);
extern M2C_UNK (*D_006B6810)(void *, s128 *);
extern M2C_UNK *D_006B6AA0;
extern M2C_UNK D_0071C248;

void func_0060A3A0(void *arg0) {
    s128 sp[2];
    M2C_UNK *var_s0;
    f32 var_f20;
    void *var_s1;

    var_s1 = arg0;
    if (M2C_FIELD(M2C_FIELD(var_s1, void **, 0x14), u8 *, 0x4B8) != 0) {
        var_f20 = 0.0f;
        var_s0 = func_0041B800(0x50);
        func_0035AB88(sp, &D_0071C248);
        func_00378100(var_s0, sp);
        M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006B6AA0;
        func_0037A6DC((s128 *) ((u8 *)var_s0 + 0x40), 0.0f);
        func_0037A6DC((s128 *) ((u8 *)var_s0 + 0x44), 0.0f);
        M2C_FIELD(var_s0, s8 *, 0x48) = 0;
        func_003781D0(var_s1, var_s0);
    }
}
