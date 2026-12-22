#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_00378100();           /* extern */
M2C_UNK func_003781D0();           /* extern */
f32 func_0037A6E4();                       /* extern */
M2C_UNK func_0037A738(void *, f32);              /* extern */
M2C_UNK *func_0041B800();              /* extern */
s32 func_0060EA84();                      /* static */
extern M2C_UNK (*D_006B67F8)(void *, s128 *);
extern M2C_UNK (*D_006B6810)(void *, s128 *);
extern M2C_UNK *D_006B6C58;
extern M2C_UNK D_0071C5D8;

void func_0060E9B4(void *arg0) {
    s128 sp[2];
    M2C_UNK *var_s0;
    void *var_s1;

    var_s0 = arg0 + 0x40;
    var_s1 = arg0;
    func_0037A738(var_s0, 1.0f);

    if (0.1f < func_0037A6E4(var_s0)) {
        if (func_0060EA84(M2C_FIELD(var_s1, void **, 0x14)) != 0) {
            var_s0 = func_0041B800(0x60);
            func_0035AB88(sp, &D_0071C5D8);
            func_00378100(var_s0, sp);
            *var_s0 = &D_006B6C58;
            func_003781D0(var_s1, var_s0);
        }

    }
}
