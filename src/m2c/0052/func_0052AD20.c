#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AFE80;
extern M2C_UNK D_006A5AE8;

void func_0052AD20(void *arg0) {
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AFE80;
    temp_t6 = M2C_FIELD(arg0, void ***, 0x8);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    func_0015A6C4(arg0 + 0xc);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A5AE8;
}
