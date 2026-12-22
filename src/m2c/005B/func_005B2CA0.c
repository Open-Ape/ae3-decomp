#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*D_006B3D98)(M2C_UNK **, M2C_UNK);

void func_005B2CA0(void *arg0) {
    void *temp_t5;
    void *temp_t6;
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0x38);
    temp_t5 = M2C_FIELD(arg0, void **, 0x20);
    if (temp_t7 != NULL) {
        M2C_FIELD(temp_t5, void **, 0x2C0) = temp_t7;
        temp_t6 = M2C_FIELD(arg0, void **, 0x38);
        M2C_FIELD(temp_t5, s128 *, 0x280) = (s128) M2C_FIELD(temp_t6, s128 *, 0);
        M2C_FIELD(temp_t5, s128 *, 0x290) = (s128) M2C_FIELD(temp_t6, s128 *, 0x10);
        M2C_FIELD(temp_t5, s128 *, 0x2A0) = (s128) M2C_FIELD(temp_t6, s128 *, 0x20);
        M2C_FIELD(temp_t5, s128 *, 0x2B0) = (s128) M2C_FIELD(temp_t6, s128 *, 0x30);
    }
}
