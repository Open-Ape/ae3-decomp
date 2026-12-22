#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003590A8();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */
M2C_UNK func_004CF5C8(M2C_UNK *);                   /* extern */
void func_001EF33C(M2C_UNK *arg0);                  /* static */
extern M2C_UNK D_006AD7B8;

void func_001EEBB4(M2C_UNK *arg0) {
    M2C_UNK *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AD7B8;
    func_003590A8();
    temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 0x14);
    if (temp_s0 != NULL) {
        func_004CF5C8(temp_s0);
        func_0041A3B0(temp_s0);
    }
    func_001EF33C(arg0);
    func_0041A3B0(arg0);
}
