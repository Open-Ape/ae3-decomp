#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK **func_0041B800();                   /* extern */
extern M2C_UNK **D_006A59FC __attribute__((weak));
extern M2C_UNK **D_006A5A98 __attribute__((weak));
extern M2C_UNK **D_006AFAD8 __attribute__((weak));

M2C_UNK **func_005254DC(s32 arg0) {
    void *p = D_006AFAD8;
    if (p != NULL && (arg0 & 0xFF)) {
        func_002AFEB8(p);
        func_0041A3B0(p);
        D_006AFAD8 = NULL;
    } else if (D_006AFAD8 == NULL) {
        p = (void *)func_0041B800(0x1c);
        func_002AFD14(p);
        D_006AFAD8 = p;
    }
    return D_006AFAD8;
}
