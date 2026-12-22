#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B3B8(void *);                      /* extern */
extern M2C_UNK D_006B0C40;
extern M2C_UNK D_006B0F20;

void func_0056040C(void *arg0) {
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0F20;
    func_0020B3B8(arg0 + 0x30);
    temp_t7 = M2C_FIELD(arg0, void ***, 0x10);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B0C40;
}
