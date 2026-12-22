#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
M2C_UNK func_0035E474(s32);                         /* extern */
M2C_UNK func_0038D4FC(void *);                      /* extern */
M2C_UNK func_0041A3B0(void *);                      /* extern */
extern s32 D_00693D20;

void func_002D8ED4(void *arg0) {
    s32 temp_a0_6;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a0_4;
    void *temp_a0_5;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_6;

    temp_a0 = M2C_FIELD(arg0, void **, 0x1B8);
    if (temp_a0 != NULL) {
        func_0038D4FC(temp_a0);
        temp_s0 = M2C_FIELD(arg0, void **, 0x1B8);
        if (temp_s0 != NULL) {
            func_0038D4FC(temp_s0);
            func_0041A3B0(temp_s0);
        }
    }
    if (M2C_FIELD(arg0, void **, 0x1B8) != NULL) {
        func_0038D4FC(M2C_FIELD(arg0, void **, 0x1B4));
        temp_s0_2 = M2C_FIELD(arg0, void **, 0x1B4);
        if (temp_s0_2 != NULL) {
            func_0038D4FC(temp_s0_2);
            func_0041A3B0(temp_s0_2);
        }
    }
    temp_a0_2 = M2C_FIELD(arg0, void **, 0x1BC);
    if (temp_a0_2 != NULL) {
        func_0038D4FC(temp_a0_2);
        temp_s0_3 = M2C_FIELD(arg0, void **, 0x1BC);
        if (temp_s0_3 != NULL) {
            func_0038D4FC(temp_s0_3);
            func_0041A3B0(temp_s0_3);
        }
    }
    temp_a0_3 = M2C_FIELD(arg0, void **, 0x1C0);
    if (temp_a0_3 != NULL) {
        func_0038D4FC(temp_a0_3);
        temp_s0_4 = M2C_FIELD(arg0, void **, 0x1C0);
        if (temp_s0_4 != NULL) {
            func_0038D4FC(temp_s0_4);
            func_0041A3B0(temp_s0_4);
        }
    }
    temp_a0_4 = M2C_FIELD(arg0, void **, 0x1C4);
    if (temp_a0_4 != NULL) {
        func_0038D4FC(temp_a0_4);
        temp_s0_5 = M2C_FIELD(arg0, void **, 0x1C4);
        if (temp_s0_5 != NULL) {
            func_0038D4FC(temp_s0_5);
            func_0041A3B0(temp_s0_5);
        }
    }
    temp_a0_5 = M2C_FIELD(arg0, void **, 0x1C8);
    if (temp_a0_5 != NULL) {
        func_0038D4FC(temp_a0_5);
        temp_s0_6 = M2C_FIELD(arg0, void **, 0x1C8);
        if (temp_s0_6 != NULL) {
            func_0038D4FC(temp_s0_6);
            func_0041A3B0(temp_s0_6);
        }
    }
    temp_a0_6 = M2C_FIELD(arg0, s32 *, 0x1DC);
    if (temp_a0_6 != -1) {
        func_0035E474(temp_a0_6);
    }
    D_00693D20 = 0;
    func_0041A3B0(arg0);
}
