#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK **func_0041B800();                   /* extern */
extern M2C_UNK **D_006A59FC __attribute__((weak));
extern M2C_UNK **D_006A5A98 __attribute__((weak));
extern M2C_UNK **D_006AFB1C __attribute__((weak));

M2C_UNK **func_005257DC(s32 arg0) {
    void *p = D_006AFB1C;
    if (p != NULL && (arg0 & 0xFF)) {
        func_002B2F24(p);
        func_0041A3B0(p);
        D_006AFB1C = NULL;
    } else if (D_006AFB1C == NULL) {
        p = (void *)func_0041B800(0x14);
        func_002B2DF8(p);
        D_006AFB1C = p;
    }
    return D_006AFB1C;
}
