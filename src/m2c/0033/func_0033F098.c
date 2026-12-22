#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
void func_00342468(M2C_UNK **arg0);                 /* static */
extern M2C_UNK D_006B37E0;

void func_0033F098(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B37E0;
    temp_t6 = M2C_FIELD(arg0, void ***, 0x44);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x40);
    if (temp_s0 != NULL) {
        func_00342468(temp_s0);
        func_0041A3B0(temp_s0);
    }
    func_0041A3B0(arg0);
}
