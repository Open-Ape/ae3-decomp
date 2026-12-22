#include "common.h"
#include "m2c_macros.h"

void *func_0015958C();                                /* extern */
M2C_UNK func_001F243C(s32);                         /* extern */
s32 func_001F273C(void *);                          /* extern */
extern s32 D_006496FC;

void func_0036B11C(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) (M2C_FIELD(arg0, s32 *, 0x14) + 1);
    func_001F243C(func_001F273C(arg0 + 0x18));
    if (D_006496FC & 0x80) {
        M2C_FIELD(arg0, s32 *, 0x1C) = func_0015958C();
    }
}
