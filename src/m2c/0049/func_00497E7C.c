#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00132930();                  /* extern */
s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK **func_0041B800();                   /* extern */
extern M2C_UNK **D_006A5A98 __attribute__((weak));

M2C_UNK **func_00497E7C(void) {
    if (D_006A5A98 == NULL) {
        M2C_UNK **p = func_0041B800(0x14);
        func_00132930(p);
        D_006A5A98 = p;
    }
    return D_006A5A98;
}
