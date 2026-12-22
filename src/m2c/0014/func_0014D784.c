#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001179A8();              /* extern */
M2C_UNK func_00118674();              /* extern */
void *func_0012FB3C();                     /* extern */
void (**func_00498AB8(M2C_UNK))();                  /* extern */
extern M2C_UNK *D_006A5AA4;
extern M2C_UNK *D_006A5AAC;

void func_0014D784(void) {
    s16 *var_s1;
    s32 var_s2;

    var_s1 = (s16 *)((u8 *)func_0012FB3C(D_006A5AAC) + 0x64);
    for (var_s2 = 0; var_s2 < 4; var_s2++) {
        s32 v = *var_s1++;
        if (v != -1) {
            func_00118674(D_006A5AA4, var_s2);
            func_001179A8(D_006A5AA4, var_s2);
        }
    }
}
