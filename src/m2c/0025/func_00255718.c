#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0016842C();     /* extern */
M2C_UNK *func_0041B800();                    /* extern */
s32 *func_0042D300(void *, void *, s32);
extern M2C_UNK *D_00649444;
extern s32 D_00649448;
extern M2C_UNK D_006EB820;

void func_00254E68(void *, void *);
void func_00255718(s32 *arg0) {
    M2C_UNK *var_s0;
    s32 *var_s1;

    var_s1 = arg0;
    var_s0 = func_0041B800(0x40);
    func_00254E68(var_s0, func_0042D300(&D_00649448, var_s1, 0x80));
    D_00649444 = var_s0;
    func_0016842C(var_s1, var_s1, &D_006EB820);
    return;
}
