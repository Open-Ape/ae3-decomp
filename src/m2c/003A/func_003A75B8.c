#include "common.h"
#include "m2c_macros.h"

void func_003A75B8(void *arg0, s32 arg1) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0x10);
    func_003A7318(M2C_FIELD(temp_t7, s32 **, 0x18), M2C_FIELD(temp_t7, u16 *, 0x2C), arg1);
}
