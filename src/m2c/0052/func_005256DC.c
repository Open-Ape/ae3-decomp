#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK **func_0041B800();                   /* extern */
extern M2C_UNK **D_006A59FC __attribute__((weak));
extern M2C_UNK **D_006A5A98 __attribute__((weak));
extern M2C_UNK **D_006AFB14 __attribute__((weak));

M2C_UNK **func_005256DC(s32 arg0) {
    void *p = D_006AFB14;
    if (p != NULL && (arg0 & 0xFF)) {
        func_002B1668(p);
        func_0041A3B0(p);
        D_006AFB14 = NULL;
    } else if (D_006AFB14 == NULL) {
        p = (void *)func_0041B800(0xac);
        func_002B1618(p);
        D_006AFB14 = p;
    }
    return D_006AFB14;
}
