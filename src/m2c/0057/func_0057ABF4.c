#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00314A9C(void *);                      /* extern */
extern M2C_UNK D_006B0C40;
extern M2C_UNK D_006B17C0;

void func_0057ABF4(void *arg0) {
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B17C0;
    func_00314A9C(arg0 + 0x1C);
    temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0C40;
}
