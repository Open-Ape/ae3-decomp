#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006B0C40;
extern M2C_UNK D_006B0DF0;
extern M2C_UNK D_006B0DF0;

void func_0055D15C(void *arg0) {
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0DF0;
    temp_t6 = M2C_FIELD(arg0, void ***, 56);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0C40;
}
