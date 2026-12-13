#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00285774(M2C_UNK, s128, void *, M2C_UNK, f32); /* extern */
M2C_UNK func_003785C8(s32);                         /* extern */

void func_005FC6B4(void *arg0) {
    void *temp_a2;

    func_003785C8(M2C_FIELD(arg0, s32 *, 0x40));
    temp_a2 = M2C_FIELD(arg0, void **, 0x14);
    func_00285774(1, M2C_FIELD(temp_a2, s128 *, 0x30), temp_a2, 0, 60.0f);
}
