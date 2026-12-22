#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A5AC0;
extern M2C_UNK D_006AD958;
extern M2C_UNK D_006A5AC0;

void func_004D81C0(void *arg0) {
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AD958;
    temp_t6 = M2C_FIELD(arg0, void ***, 4);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A5AC0;
}
