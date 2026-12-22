#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */
extern M2C_UNK D_006A5AC0;
extern M2C_UNK D_006B6FD8;

void func_00384C50(M2C_UNK *arg0) {
    M2C_UNK *temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B6FD8;
    temp_t6 = M2C_FIELD(arg0, M2C_UNK **, 4);
    if (temp_t6 != NULL) {
        func_0041A3B0(temp_t6);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A5AC0;
    func_0041A3B0(arg0);
}
