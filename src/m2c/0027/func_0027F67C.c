#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0026C944();                      /* extern */
M2C_UNK func_00279118();                      /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
M2C_UNK func_0051C784();                      /* extern */
M2C_UNK func_0051CA54();                      /* extern */
M2C_UNK func_0051D088();                      /* extern */
M2C_UNK func_0051D0B8();                      /* extern */
M2C_UNK func_0051D0F4();                      /* extern */
void func_0051D144(s32, s32, s32);
M2C_UNK func_0051D154();                      /* extern */
void func_0051D180(s32, s32, s32);
M2C_UNK func_0051D1CC();                      /* extern */
M2C_UNK func_0051D240();                      /* extern */
M2C_UNK func_0051D2B4();                      /* extern */
M2C_UNK func_0051D328();                      /* extern */
M2C_UNK func_0051D39C();                      /* extern */

void func_0027F67C(void *arg0) {
    void **temp_a0;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_6;
    void *temp_s1;

    func_0051C784(M2C_FIELD(arg0, void **, 0x24));
    temp_s0 = M2C_FIELD(arg0, void **, 0x24);
    if (temp_s0 != NULL) {
        func_0051D0B8(temp_s0 + 0xC);
        func_0051D088(temp_s0);
        func_0041A3B0(temp_s0);
    }
    temp_s1 = M2C_FIELD(arg0, void **, 0x28);
    if (temp_s1 != NULL) {
        temp_s0_2 = M2C_FIELD(temp_s1, void **, 0x60);
        if (temp_s0_2 != NULL) {
            func_0051CA54(temp_s0_2);
            func_0041A3B0(temp_s0_2);
        }
        func_0051D39C(temp_s1 + 0x50);
        func_0051D328(temp_s1 + 0x40);
        func_0051D2B4(temp_s1 + 0x30);
        func_0051D240(temp_s1 + 0x20);
        func_0051D1CC(temp_s1 + 0x10);
        { s32 a = M2C_FIELD(temp_s1, s32 *, 4); func_0051D180(a, M2C_FIELD(temp_s1, s32 *, 8), 0); }
        func_0051D154(temp_s1);
        func_0041A3B0(temp_s1);
    }
    temp_s0_3 = M2C_FIELD(arg0, void **, 0x2C);
    if (temp_s0_3 != NULL) {
        func_0026C944(temp_s0_3);
        func_0041A3B0(temp_s0_3);
    }
    temp_s0_4 = M2C_FIELD(arg0, void **, 0x30);
    if (temp_s0_4 != NULL) {
        func_00279118(temp_s0_4);
        func_0041A3B0(temp_s0_4);
    }
    temp_a0 = M2C_FIELD(arg0, void ***, 0x48);
    if (temp_a0 != NULL) {
        M2C_FIELD(*temp_a0, void (**)(void **), 4)(temp_a0);
    }
    temp_s0_5 = M2C_FIELD(arg0, void **, 0x50);
    if (temp_s0_5 != NULL) {
        func_0027EE78(temp_s0_5);
        func_0041A3B0(temp_s0_5);
    }
    func_0041A3B0(M2C_FIELD(arg0, void **, 0x4C));
    temp_s0_6 = M2C_FIELD(arg0, void **, 0x34);
    if (temp_s0_6 == NULL) {
        return;
    }
    func_0051D144(M2C_FIELD(temp_s0_6, s32 *, 0), M2C_FIELD(temp_s0_6, s32 *, 4), 0);
    func_0051D0F4(temp_s0_6);
    func_0041A3B0(temp_s0_6);
}
