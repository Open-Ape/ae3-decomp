#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00132930(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
extern M2C_UNK D_006A5A50;
extern M2C_UNK **D_006A5A98;
extern M2C_UNK D_006A5AC0;

void func_004982F0(M2C_UNK **arg0) {
    M2C_UNK **temp_v0;

    *arg0 = &D_006A5A50;
    if (D_006A5A98 == NULL) {
        temp_v0 = func_0041B800(0x14);
        func_00132930(temp_v0);
        D_006A5A98 = temp_v0;
    }
    *arg0 = &D_006A5AC0;
    func_0041A3B0(arg0);
}
