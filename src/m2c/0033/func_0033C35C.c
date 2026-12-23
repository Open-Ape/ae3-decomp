#include "common.h"
#include "m2c_macros.h"

void func_0033A950(void *, u8);

void func_0033C35C(void *arg0, s32 arg1) {
    u8 temp_s1;
    void *temp_t7;

    temp_s1 = arg1 & 0xFF;
    temp_t7 = M2C_FIELD(arg0, void **, 4);
    if (temp_t7 != NULL) {
        func_0033A950(temp_t7, temp_s1);
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *, u8), 0x14)(arg0, temp_s1);
}
