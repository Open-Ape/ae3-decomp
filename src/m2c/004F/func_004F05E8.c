#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK **func_0041B800();                   /* extern */
extern M2C_UNK **D_006A59FC __attribute__((weak));
extern M2C_UNK **D_006A5A98 __attribute__((weak));
extern M2C_UNK **D_006AE668 __attribute__((weak));

M2C_UNK **func_004F05E8(s32 arg0) {
    void *p = D_006AE668;
    if (p != NULL && (arg0 & 0xFF)) {
        func_002B3DAC(p);
        func_0041A3B0(p);
        D_006AE668 = NULL;
    } else if (D_006AE668 == NULL) {
        p = (void *)func_0041B800(0x20);
        func_002B3CA0(p);
        D_006AE668 = p;
    }
    return D_006AE668;
}
