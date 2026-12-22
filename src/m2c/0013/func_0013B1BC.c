#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001179A8();              /* extern */
M2C_UNK func_00118674();              /* extern */
void *func_0012FB3C();                     /* extern */
void (**func_00498AB8(M2C_UNK))();                  /* extern */
extern M2C_UNK *D_006A5AA4;
extern M2C_UNK *D_006A5AAC;

void func_0013B1BC(void) {
    s16 *p;
    s32 i;

    p = (s16 *)((u8 *)func_0012FB3C(D_006A5AAC) + 0x64);
    for (i = 0; i < 4; i++) {
        s16 t = *p++;
        if (t != -1) {
            func_00118674(D_006A5AA4, i);
            func_001179A8(D_006A5AA4, i);
        }
    }
}
