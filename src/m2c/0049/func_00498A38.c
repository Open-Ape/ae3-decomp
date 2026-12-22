#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK func_0038CE68();                  /* extern */
M2C_UNK func_0038CF88();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK **func_0041B800();                   /* extern */
M2C_UNK **func_00498A38();                  /* static */
extern M2C_UNK **D_006A59FC __attribute__((weak));
extern M2C_UNK **D_006A5A98 __attribute__((weak));
extern M2C_UNK **D_006A5B00;
extern M2C_UNK **D_006A5B00 __attribute__((weak));

M2C_UNK **func_00498A38(s32 arg0) {
    void *p = D_006A5B00;
    if (p != NULL && (arg0 & 0xFF)) {
        func_0038CF88(p);
        func_0041A3B0(p);
        D_006A5B00 = NULL;
    } else if (D_006A5B00 == NULL) {
        p = (void *)func_0041B800(0x10);
        func_0038CE68(p);
        D_006A5B00 = p;
    }
    return D_006A5B00;
}
