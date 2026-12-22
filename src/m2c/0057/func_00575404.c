#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00220A78();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B0C40;
extern M2C_UNK D_006B1600;

void func_00575404(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1600;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x88);
    if (temp_s0 != NULL) {
        func_00220A78(temp_s0);
        func_0041A3B0(temp_s0);
    }
    temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0C40;
    func_0041A3B0(arg0);
}
