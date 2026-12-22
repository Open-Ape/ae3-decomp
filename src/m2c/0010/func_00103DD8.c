#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00275BC4();                    /* extern */
M2C_UNK func_002801EC();                    /* extern */
s32 func_00281870();                                /* extern */
s32 func_0028197C();                  /* extern */
M2C_UNK func_0035AB88();        /* extern */
M2C_UNK func_0041A3B0();                    /* extern */
extern M2C_UNK (**D_0062E984)();
extern M2C_UNK D_006B8140;

void func_00103DD8(void *arg0) {
    u8 sp[0x20];
    s32 temp_s0;
    void ***temp_s0_2;

    if (M2C_FIELD(arg0, s32 *, 0xDC) != 0) {
        temp_s0 = func_00281870();
        func_0035AB88(sp, &D_006B8140);
        func_002801EC(func_0028197C(temp_s0, sp), M2C_FIELD(arg0, s32 *, 0xDC));
        M2C_FIELD(arg0, s32 *, 0xDC) = 0;
    }
    temp_s0_2 = M2C_FIELD(arg0, void ****, 0xE0);
    if (temp_s0_2 != NULL) {
        func_00275BC4(temp_s0_2);
        func_0041A3B0(temp_s0_2);
        M2C_FIELD(arg0, void ****, 0xE0) = NULL;
    }
}
