#include "common.h"
#include "m2c_macros.h"

M2C_UNK collision_addSphere(M2C_UNK, s128, f32, void *, M2C_UNK);

void State_warpout_onPreDraw(void *arg0) {
    void *temp_a2;

    temp_a2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), void **, 0x14);
    collision_addSphere(1, M2C_FIELD(temp_a2, s128 *, 0x30), 30.0f, temp_a2, 0);
}
