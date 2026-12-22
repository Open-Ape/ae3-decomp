#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
void func_0031C6A0(void *, s128, s32);    /* extern */

void func_0057F9B0(void *arg0) {
    void **temp_a0;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 8);
    temp_a0 = M2C_FIELD(temp_s0, void ***, 0x8C);
    func_0031C6A0((u8 *)temp_s0 + 0xA0, M2C_FIELD(*temp_a0, s128 (**)(void **), 8)(temp_a0), 0);
    M2C_FIELD(temp_s0, s8 *, 0x4EC) = 1;
}
