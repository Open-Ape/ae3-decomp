#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_0049E200(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006A5E20;
extern M2C_UNK D_006A5E78;

void func_001629B8(void *arg0) {
    M2C_UNK **temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A5E20;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x14);
    if (temp_s0 != NULL) {
        func_0049E200(temp_s0);
        func_0041A3B0(temp_s0);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A5E78;
}
