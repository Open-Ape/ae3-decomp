#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */
M2C_UNK func_004CF474(M2C_UNK *);                   /* extern */
extern M2C_UNK D_006AD828;

void func_001EF3C4(M2C_UNK *arg0) {
    M2C_UNK *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AD828;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 8);
    if (temp_s0 != NULL) {
        func_004CF474(temp_s0);
        func_0041A3B0(temp_s0);
    }
    func_0041A3B0(arg0);
}
