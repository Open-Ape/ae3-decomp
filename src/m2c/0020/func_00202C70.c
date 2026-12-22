#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
M2C_UNK func_004D1330(M2C_UNK **);                  /* extern */
extern M2C_UNK **D_006477E8;

void func_00202C70(void) {
    M2C_UNK **temp_v0;

    temp_v0 = func_0041B800(0x60);
    func_004D1330(temp_v0);
    D_006477E8 = temp_v0;
}
