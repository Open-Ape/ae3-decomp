#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                    /* extern */
M2C_UNK func_005E88A4();                    /* extern */
extern void *D_006999C0;
extern void *D_006A2E98;
extern void *D_006B58C8;

void func_005EBBD4(void ***arg0) {
    s32 temp_t6;

    M2C_FIELD(arg0, void ***, 0) = &D_006B58C8;
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x58);
    D_006999C0 = NULL;
    func_005E88A4(temp_t6, (s32) (M2C_FIELD(arg0, s32 *, 0x60) - temp_t6) >> 2);
    M2C_FIELD(arg0, void ***, 0) = &D_006A2E98;
    func_0041A3B0(arg0);
    return;
}
