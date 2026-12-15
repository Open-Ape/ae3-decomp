/* matching device: -fno-schedule-insns for retail instruction order */
#include "common.h"
#include "m2c_macros.h"

void func_0038BE04(M2C_UNK *);
void func_0038BE18(M2C_UNK *);
extern M2C_UNK D_006925C8;
extern u8 D_006925D8[4];


void func_002A1A10(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = arg1 ^ 0xFFFF;
    if ((temp_s0 | (arg0 ^ 1)) == 0) {
        func_0038BE04(&D_006925C8);
        D_006925D8[0] = 0;
        /* matching device: reserve t6 across this operation */
        __asm__ volatile ("" ::: "$14");
        D_006925D8[3] = 0;
        D_006925D8[1] = 0;
        D_006925D8[2] = 0;
    }
    if ((temp_s0 | arg0) == 0) {
        func_0038BE18(&D_006925C8);
    }
}
