#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038ADB4();                  /* extern */
M2C_UNK func_0038B048();             /* extern */
M2C_UNK func_0038C18C();                  /* extern */
M2C_UNK func_0038D4FC();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK **func_0041B800();                   /* extern */
extern M2C_UNK **D_006A5B08;

void func_0053CE68(void *arg0) {
    M2C_UNK **temp_a0;
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;
    M2C_UNK **temp_s0_3;
    M2C_UNK **temp_v0;

    if (M2C_FIELD(arg0, s32 *, 0x54) >= 0) {
        if (D_006A5B08 == NULL) {
            temp_v0 = func_0041B800(0x1000);
            func_0038ADB4(temp_v0);
            D_006A5B08 = temp_v0;
        }
        func_0038B048(D_006A5B08, M2C_FIELD(arg0, s32 *, 0x54));
    }
    func_0038D4FC(M2C_FIELD(arg0, M2C_UNK ***, 0x48));
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x48);
    if (temp_s0 != NULL) {
        func_0038D4FC(temp_s0);
        func_0041A3B0(temp_s0);
    }
    temp_a0 = M2C_FIELD(arg0, M2C_UNK ***, 0x50);
    if (temp_a0 != NULL) {
        func_0038D4FC(temp_a0);
        temp_s0_2 = M2C_FIELD(arg0, M2C_UNK ***, 0x50);
        if (temp_s0_2 != NULL) {
            func_0038D4FC(temp_s0_2);
            func_0041A3B0(temp_s0_2);
        }
    }
    temp_s0_3 = M2C_FIELD(arg0, M2C_UNK ***, 0x4C);
    if (temp_s0_3 == NULL) {
        return;
    }
    func_0038C18C(temp_s0_3);
    func_0041A3B0(temp_s0_3);
}
