#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006B4A90;
extern M2C_UNK D_006B4BC8;

void func_005D2188(void *arg0) {
    void **temp_t6;
    void **temp_t7;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B4A90;
    temp_t6 = M2C_FIELD(arg0, void ***, 0x70);
    if (temp_t6 != NULL) {
        M2C_FIELD(*temp_t6, void (**)(void **), 0xC)(temp_t6);
    }
    temp_t7 = M2C_FIELD(arg0, void ***, 0x74);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 0xC)(temp_t7);
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B4BC8;
}
