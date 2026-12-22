#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
M2C_UNK func_004F203C(M2C_UNK **);                  /* extern */
void func_00234F7C();                               /* static */
extern M2C_UNK **D_00649090;

void func_00234EA8(void) {
    M2C_UNK **temp_v0;

    temp_v0 = func_0041B800(0x490);
    func_004F203C(temp_v0);
    D_00649090 = temp_v0;
    func_00234F7C();
}
