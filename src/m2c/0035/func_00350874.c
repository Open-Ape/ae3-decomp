#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0031C2C8(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK **D_00697CF4;
extern M2C_UNK **D_00697CF8;

void func_00350874(void) {
    M2C_UNK **temp_s0;

    func_00346CF4();
    temp_s0 = D_00697CF8;
    if (temp_s0 != NULL) {
        func_0031C2C8(temp_s0);
        func_0041A3B0(temp_s0);
        D_00697CF8 = NULL;
    }
    if (D_00697CF4 != NULL) {
        func_0041A3B0(D_00697CF4);
        D_00697CF4 = NULL;
    }
}
