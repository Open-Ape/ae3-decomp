#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006B0C40;
extern M2C_UNK D_006B1020;

void func_00562E30(void *arg0) {
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1020;
    temp_t6 = M2C_FIELD(arg0, void ***, 16);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0C40;
}
