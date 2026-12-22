#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00314A9C(void *);                      /* extern */
M2C_UNK func_0031508C(void *);                      /* extern */
extern M2C_UNK D_006B0C40;
extern M2C_UNK D_006B1740;

void func_0057A100(void *arg0) {
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1740;
    func_0031508C(arg0 + 0x20);
    func_00314A9C(arg0 + 0x14);
    temp_t7 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0C40;
}
