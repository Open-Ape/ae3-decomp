#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004CB514(void *);                      /* extern */

void func_001E6858(void *arg0) {
    void *temp_t5;

    func_004CB514(M2C_FIELD(arg0, void **, 0x18));
    temp_t5 = M2C_FIELD(arg0, void **, 0x18);
    M2C_FIELD(temp_t5, s32 *, 0x70) = (s32) (M2C_FIELD(temp_t5, s32 *, 0x70) + 4);
    M2C_FIELD(temp_t5, s32 *, 0x9C) = (s32) (M2C_FIELD(temp_t5, s32 *, 0x9C) + 4);
}
