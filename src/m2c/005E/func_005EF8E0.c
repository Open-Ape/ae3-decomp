#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A32A8;
extern M2C_UNK D_006B5D28;

void func_005EF8E0(void *arg0) {
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B5D28;
    temp_t6 = M2C_FIELD(arg0, void ***, 0x90);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A32A8;
}
