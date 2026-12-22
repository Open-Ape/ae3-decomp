#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00388608();                      /* extern */
M2C_UNK func_0041A3B0();                    /* extern */
extern void *D_006A32A8;
extern void *D_006B7220;

void func_0061835C(void ***arg0) {
    void **temp_t6;

    M2C_FIELD(arg0, void ***, 0) = &D_006B7220;
    temp_t6 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    func_00388608((u8 *)arg0 + 0x40);
    M2C_FIELD(arg0, void ***, 0) = &D_006A32A8;
    func_0041A3B0(arg0);
}
