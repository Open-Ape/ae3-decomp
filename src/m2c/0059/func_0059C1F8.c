#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00335F9C(void *);                      /* extern */

void func_0059C1F8(void *arg0) {
    void *temp_t5;

    temp_t5 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_t5, s32 *, 0x48C) = (s32) ((M2C_FIELD(temp_t5, s32 *, 0x48C) & ~0x200) | 0x400);
    func_00335F9C(temp_t5);
}
