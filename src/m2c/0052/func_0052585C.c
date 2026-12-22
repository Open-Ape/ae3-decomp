#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK **func_0041B800();                   /* extern */
extern M2C_UNK **D_006A59FC __attribute__((weak));
extern M2C_UNK **D_006A5A98 __attribute__((weak));
extern M2C_UNK **D_006AFB20 __attribute__((weak));

M2C_UNK **func_0052585C(s32 arg0) {
    void *p = D_006AFB20;
    if (p != NULL && (arg0 & 0xFF)) {
        func_002B3304(p);
        func_0041A3B0(p);
        D_006AFB20 = NULL;
    } else if (D_006AFB20 == NULL) {
        p = (void *)func_0041B800(0xc);
        func_002B31DC(p);
        D_006AFB20 = p;
    }
    return D_006AFB20;
}
