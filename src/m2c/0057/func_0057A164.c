#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00314A9C();                      /* extern */
M2C_UNK func_0031508C();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B0C40;
extern M2C_UNK D_006B1740;

void func_0057A164(M2C_UNK **arg0) {
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1740;
    func_0031508C((u8 *)arg0 + 0x20);
    func_00314A9C((u8 *)arg0 + 0x14);
    temp_t7 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0C40;
    func_0041A3B0(arg0);
}
