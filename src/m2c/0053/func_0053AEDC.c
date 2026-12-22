#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK **func_0041B800();                   /* extern */
extern M2C_UNK **D_006A5A98 __attribute__((weak));
extern M2C_UNK **D_006A5B08 __attribute__((weak));

M2C_UNK **func_0053AEDC(void) {
    if (D_006A5B08 == NULL) {
        M2C_UNK **p = func_0041B800(0x1000);
        func_0038ADB4(p);
        D_006A5B08 = p;
    }
    return D_006A5B08;
}
