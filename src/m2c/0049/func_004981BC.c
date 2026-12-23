#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00117D78();
M2C_UNK func_00132930();
void func_00132988(void *, s32);
s32 (***func_0015DCDC(s32, s32))(M2C_UNK);
M2C_UNK **func_0041B800();
extern M2C_UNK **D_006318B8;
extern M2C_UNK **D_006A59FC __attribute__((weak));
extern M2C_UNK **D_006A5A98 __attribute__((weak));

void func_004981BC(void) {
    if (D_006A5A98 == NULL) {
        void *p = (void *)func_0041B800(0x14);
        func_00132930(p);
        D_006A5A98 = p;
    }
    func_00132988(D_006A5A98, 3);
    func_00117D78(D_006318B8);
}
