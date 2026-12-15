/* matching device: -fno-optimize-sibling-calls for instruction selection and scheduling */
#include "common.h"
#include "m2c_macros.h"
void func_0027EFE4();                    /* extern */
void func_0027F0BC();                    /* extern */
s32 func_00512278();                      /* extern */
void func_00513AE0();                      /* extern */
void func_00513B98();           /* extern */

void func_00513388(void *arg0) {
    void *var_s0;
    void *var_s1;

    var_s1 = arg0;
    if (M2C_FIELD(arg0, u8 *, 0x14) != 0) {
        func_0027EFE4(M2C_FIELD(arg0, s32 *, 0x40), arg0 + 0x20);
    } else {
        func_0027F0BC(M2C_FIELD(arg0, s32 *, 0x40), arg0 + 0x20);
    }
    var_s0 = var_s1 + 4;
    func_00513B98(M2C_FIELD(var_s1, s32 *, 8), M2C_FIELD(var_s1, s32 *, 0xC), 0);
    func_00513AE0(var_s0);
    func_00512278(var_s1);
}
