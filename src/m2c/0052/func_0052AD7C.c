#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015A6C4();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A5AE8;
extern M2C_UNK D_006AFE80;

void func_0052AD7C(M2C_UNK **arg0) {
    void **temp_t6;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AFE80;
    temp_t6 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 4)(temp_t6);
    }
    func_0015A6C4((u8 *)arg0 + 0xC);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A5AE8;
    func_0041A3B0(arg0);
}
