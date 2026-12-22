#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006A5AC0;
extern M2C_UNK D_006AD958;

void func_004D8214(M2C_UNK **arg0) {
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AD958;
    temp_t6 = M2C_FIELD(arg0, void ***, 4);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A5AC0;
    func_0041A3B0(arg0);
}
