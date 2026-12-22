#include "common.h"
#include "m2c_macros.h"

void *func_002907FC(s32);

M2C_UNK func_00370718(M2C_UNK *, M2C_UNK *);        /* extern */
s32 func_00370810(M2C_UNK *, s32);              /* extern */
M2C_UNK func_00428B80(void (*)());                  /* extern */
void func_00290A80();                               /* static */
extern M2C_UNK D_006EF4A8;
extern s8 D_0073FCD8;
extern M2C_UNK D_0073FCE0;

s32 func_00290864(void *arg0) {
    if (D_0073FCD8 == 0) {
        func_00370718(&D_0073FCE0, &D_006EF4A8);
        D_0073FCD8 = 1;
        func_00428B80(func_00290A80);
    }
    return func_00370810(&D_0073FCE0, (s32)func_002907FC(M2C_FIELD(arg0, s32 *, 0x28)) + 0x20);
}
