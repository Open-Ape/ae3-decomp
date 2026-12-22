#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B0C20;
extern M2C_UNK D_006B0C40;

void func_00558124(M2C_UNK **arg0) {
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0C20;
    temp_t6 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0C40;
    func_0041A3B0(arg0);
}
