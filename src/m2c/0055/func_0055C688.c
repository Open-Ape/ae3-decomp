#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B0C40;
extern M2C_UNK D_006B0D50;

void func_0055C688(M2C_UNK **arg0) {
    M2C_UNK **temp_t6;
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0D50;
    temp_t6 = M2C_FIELD(arg0, M2C_UNK ***, 0x90);
    if (temp_t6 != NULL) {
        *temp_t6 = NULL;
        func_0041A3B0(temp_t6);
    }
    temp_t7 = M2C_FIELD(arg0, void ***, 0x28);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0C40;
    func_0041A3B0(arg0);
}
