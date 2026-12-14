#include "common.h"
#include "m2c_macros.h"

void func_005CADF0(void *, s32 *, s32 *);


void func_0037CA4C(void *arg0, s32 arg1) {
    s32 *temp_t6;
    void *temp_t5;

    temp_t5 = M2C_FIELD(arg0, void **, 0);
    temp_t6 = M2C_FIELD(temp_t5, s32 **, 0x94);
    if (temp_t6 != M2C_FIELD(temp_t5, s32 **, 0x98)) {
        if (temp_t6 != NULL) {
            *temp_t6 = arg1;
        }
        M2C_FIELD(temp_t5, s32 **, 0x94) = (s32 *) (temp_t6 + 1);
    } else {
        func_005CADF0((u8 *)temp_t5 + 0x90, temp_t6, &arg1);
    }
}
