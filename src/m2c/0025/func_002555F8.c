#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00255240();                     /* extern */
M2C_UNK func_0041A3B0();                     /* extern */
extern void **D_00649670;
extern void **D_00649674;
extern void **D_00649678;

void func_002555F8(void) {
    void **temp_s0;
    void **temp_s0_2;
    void **temp_s0_3;

    temp_s0 = D_00649670;
    if (temp_s0 != NULL) {
        func_00255240(temp_s0);
        func_0041A3B0(temp_s0);
    }
    D_00649670 = NULL;
    temp_s0_2 = D_00649674;
    if (temp_s0_2 != NULL) {
        func_00255240(temp_s0_2);
        func_0041A3B0(temp_s0_2);
    }
    D_00649674 = NULL;
    temp_s0_3 = D_00649678;
    if (temp_s0_3 != NULL) {
        func_00255240(temp_s0_3);
        func_0041A3B0(temp_s0_3);
    }
    D_00649678 = NULL;
}
