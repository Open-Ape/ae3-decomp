#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0016525C();             /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B0C40;
extern M2C_UNK D_006B1040;

void func_0056519C(M2C_UNK **arg0) {
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1040;
    func_0016525C((u8 *)arg0 + 0x1A0, 1);
    func_0016525C((u8 *)arg0 + 0x1A4, 1);
    func_0016525C((u8 *)arg0 + 0x1A8, 1);
    temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0C40;
    func_0041A3B0(arg0);
}
