#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0031C238(M2C_UNK **);                  /* extern */
M2C_UNK func_00346C74();                            /* extern */
M2C_UNK func_0034A95C(M2C_UNK **);                  /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
extern M2C_UNK **D_00697CF4;
extern M2C_UNK **D_00697CF8;

void func_00350820(void) {
    M2C_UNK **temp_v0;
    M2C_UNK **temp_v0_2;

    temp_v0 = func_0041B800(0xF4);
    func_0034A95C(temp_v0);
    D_00697CF4 = temp_v0;
    temp_v0_2 = func_0041B800(4);
    func_0031C238(temp_v0_2);
    D_00697CF8 = temp_v0_2;
    func_00346C74();
}
