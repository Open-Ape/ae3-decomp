#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00124E44();
M2C_UNK func_00124F84();
s32 (***func_0015DCDC(s32, s32))(M2C_UNK);
M2C_UNK func_0041A3B0();
M2C_UNK **func_0041B800();
extern M2C_UNK **D_006A59FC __attribute__((weak));
extern M2C_UNK **D_006A5A98 __attribute__((weak));

M2C_UNK **func_00497C90(s32 arg0) {
    void *p = D_006A59FC;
    if (p != NULL && (arg0 & 0xFF)) {
        func_00124F84(p);
        func_0041A3B0(p);
        D_006A59FC = NULL;
    } else if (D_006A59FC == NULL) {
        p = (void *)func_0041B800(0x3C);
        func_00124E44(p);
        D_006A59FC = p;
    }
    return D_006A59FC;
}
