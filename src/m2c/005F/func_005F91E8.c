#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B944();                         /* extern */
M2C_UNK func_00378B88();                    /* extern */
M2C_UNK func_0037D6B8();                      /* extern */
M2C_UNK func_00381D38();                      /* extern */
M2C_UNK func_0041A3B0();                    /* extern */
M2C_UNK func_0048C270();                    /* extern */
M2C_UNK func_005F8040();                      /* extern */
extern void *D_006A2E98;
extern void *D_006B5E20;

void func_005F91E8(void ***arg0) {
    s32 temp_t7_2;
    s32 temp_t7_3;
    s32 temp_t7_4;
    void ***temp_s0;
    void ***temp_s0_2;
    void **temp_t7;

    M2C_FIELD(arg0, void ***, 0) = &D_006B5E20;
    temp_s0 = M2C_FIELD(arg0, void ****, 0x10A8);
    if (temp_s0 != NULL) {
        func_00378B88(temp_s0);
        func_0041A3B0(temp_s0);
    }
    temp_s0_2 = M2C_FIELD(arg0, void ****, 0xF8C);
    if (temp_s0_2 != NULL) {
        func_00378B88(temp_s0_2);
        func_0041A3B0(temp_s0_2);
    }
    temp_t7 = M2C_FIELD(arg0, void ***, 0x1004);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    func_0020B944(M2C_FIELD(arg0, s32 *, 0x1000));
    func_00381D38((u8 *)arg0 + 0x10E8);
    func_0037D6B8((u8 *)arg0 + 0x10D4);
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 0x10C4);
    func_0048C270(temp_t7_2, (s32) (M2C_FIELD(arg0, s32 *, 0x10CC) - temp_t7_2) >> 2);
    temp_t7_3 = M2C_FIELD(arg0, s32 *, 0x10B8);
    func_0048C270(temp_t7_3, (s32) (M2C_FIELD(arg0, s32 *, 0x10C0) - temp_t7_3) >> 2);
    temp_t7_4 = M2C_FIELD(arg0, s32 *, 0x10AC);
    func_0048C270(temp_t7_4, (s32) (M2C_FIELD(arg0, s32 *, 0x10B4) - temp_t7_4) >> 2);
    func_005F8040((u8 *)arg0 + 0xF74);
    M2C_FIELD(arg0, void ***, 0) = &D_006A2E98;
    func_0041A3B0(arg0);
}
