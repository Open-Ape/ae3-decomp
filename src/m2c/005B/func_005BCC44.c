#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B944();                         /* extern */
M2C_UNK func_00240E50();                    /* extern */
M2C_UNK func_002801EC();                    /* extern */
s32 func_00281870();                                /* extern */
s32 func_0028197C();                  /* extern */
M2C_UNK func_0035AB88();        /* extern */
M2C_UNK func_0041A3B0();                    /* extern */
extern void *D_006A2E98;
extern void *D_006B42E8;
extern M2C_UNK D_00715B40;

void func_005BCC44(void ***arg0) {
    u8 sp[0x20];
    s32 temp_s0;
    void ***temp_s0_2;
    void ***temp_s0_3;
    void ***temp_s0_4;
    void **temp_a0;

    M2C_FIELD(arg0, void ***, 0) = &D_006B42E8;
    if (M2C_FIELD(arg0, s32 *, 0x180) != 0) {
        temp_s0 = func_00281870();
        func_0035AB88(sp, &D_00715B40);
        func_002801EC(func_0028197C(temp_s0, sp), M2C_FIELD(arg0, s32 *, 0x180));
    }
    temp_s0_2 = M2C_FIELD(arg0, void ****, 0x2E4);
    if (temp_s0_2 != NULL) {
        func_00240E50(temp_s0_2);
        func_0041A3B0(temp_s0_2);
    }
    temp_s0_3 = M2C_FIELD(arg0, void ****, 0x2E8);
    if (temp_s0_3 != NULL) {
        func_00240E50(temp_s0_3);
        func_0041A3B0(temp_s0_3);
    }
    temp_s0_4 = M2C_FIELD(arg0, void ****, 0x2EC);
    if (temp_s0_4 != NULL) {
        func_00240E50(temp_s0_4);
        func_0041A3B0(temp_s0_4);
    }
    if (M2C_FIELD(arg0, s32 *, 0x30C) != 0) {
        temp_a0 = M2C_FIELD(arg0, void ***, 0x310);
        if (temp_a0 != NULL) {
            M2C_FIELD(*temp_a0, void (**)(void **), 4)(temp_a0);
        }
        func_0020B944(M2C_FIELD(arg0, s32 *, 0x30C));
    }
    M2C_FIELD(arg0, void ***, 0) = &D_006A2E98;
    func_0041A3B0(arg0);
}
