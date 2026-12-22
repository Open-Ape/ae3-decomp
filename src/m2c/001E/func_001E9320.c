#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001DF07C();                   /* extern */
M2C_UNK func_001E26D4();                   /* extern */
M2C_UNK func_001E91E0();                   /* extern */
M2C_UNK func_001E9308();                   /* extern */
M2C_UNK func_001EA70C();                            /* extern */
M2C_UNK func_001F15AC();                   /* extern */
M2C_UNK func_00288498();   /* extern */
M2C_UNK *func_0041B800();               /* extern */
void func_001EA744();                               /* static */
void func_001EB458();                               /* static */
extern M2C_UNK *D_0063F920;
extern u8 D_0063F924;
extern M2C_UNK *D_0063F928;
extern M2C_UNK *D_0063F92C;
extern M2C_UNK *D_0063F930;

void func_001E9320(void) {
    M2C_UNK *temp_v0;
    M2C_UNK *temp_v0_2;
    M2C_UNK *temp_v0_3;
    M2C_UNK *temp_v0_4;

#ifndef VERSION_SCPS_15096
    D_0063F924 = 1;
#endif
    temp_v0 = func_0041B800(4);
    func_001E9308(temp_v0);
    D_0063F920 = temp_v0;
    func_001E91E0(temp_v0);
    temp_v0_2 = func_0041B800(8);
    D_0063F92C = temp_v0_2;
    func_001E26D4(temp_v0_2);
    temp_v0_3 = func_0041B800(4);
    func_001DF07C(temp_v0_3);
    D_0063F930 = temp_v0_3;
    func_001DF270(temp_v0_3);
    func_001EB458();
    temp_v0_4 = func_0041B800(0xC);
    D_0063F928 = temp_v0_4;
    func_001F15AC(temp_v0_4);
    func_001EA70C();
    func_001EA744();
    func_00288498(0xC, 0x40, 0);
}
