#include "common.h"
#include "m2c_macros.h"

s32 *monkeyListIterator_increment(s32 *arg0) {
    s32 temp_t7;
    s32 temp_t7_3;
    void *temp_t7_2;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0) + 0x70;
    M2C_FIELD(arg0, s32 *, 0) = temp_t7;
    if (temp_t7 == M2C_FIELD(arg0, s32 *, 8)) {
        temp_t7_2 = M2C_FIELD(arg0, void **, 0xC);
        temp_t7_3 = M2C_FIELD(temp_t7_2, s32 *, 4);
        M2C_FIELD(arg0, void **, 0xC) = (void *) (temp_t7_2 + 4);
        M2C_FIELD(arg0, s32 *, 0) = temp_t7_3;
        M2C_FIELD(arg0, s32 *, 4) = temp_t7_3;
        M2C_FIELD(arg0, s32 *, 8) = (s32) (temp_t7_3 + 0x1C0);
    }
    return arg0;
}
