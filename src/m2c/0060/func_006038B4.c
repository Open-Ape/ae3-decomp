#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00285774(M2C_UNK, s128, void *, M2C_UNK, f32); /* extern */

void func_006038B4(void *arg0) {
    void *temp_a2;

    temp_a2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x14);
    func_00285774(1, M2C_FIELD(temp_a2, s128 *, 0x30), temp_a2, 0, 30.0f);
}
