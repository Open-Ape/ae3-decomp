#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001236E4();
M2C_UNK func_00123714();
s32 (***func_0015DCDC(s32, s32))(M2C_UNK);
M2C_UNK func_0041A3B0();
M2C_UNK **func_0041B800();
M2C_UNK **func_00498AB8();
extern M2C_UNK **D_006A59FC __attribute__((weak));
extern M2C_UNK **D_006A5A98 __attribute__((weak));
extern M2C_UNK **D_006A5B04;
extern M2C_UNK **D_006A5B04 __attribute__((weak));

M2C_UNK **func_00498AB8(s32 arg0) {
    void *p = D_006A5B04;
    if (p != NULL && (arg0 & 0xFF)) {
        func_00123714(p);
        func_0041A3B0(p);
        D_006A5B04 = NULL;
    } else if (D_006A5B04 == NULL) {
        p = (void *)func_0041B800(0x24);
        func_001236E4(p);
        D_006A5B04 = p;
    }
    return D_006A5B04;
}
