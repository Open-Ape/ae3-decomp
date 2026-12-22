#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00314A9C(void *);                      /* extern */
extern M2C_UNK D_006B0C40;
extern M2C_UNK D_006B15A0;

void func_005747C0(void *arg0) {
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B15A0;
    func_00314A9C(arg0 + 0x70);
    temp_t7 = M2C_FIELD(arg0, void ***, 16);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0C40;
}
