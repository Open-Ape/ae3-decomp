#include "common.h"
#include "m2c_macros.h"

M2C_UNK Animator_setFirstTime(s32, f32);
M2C_UNK Model_setMatrix(void *, s128 *);
s128 *EntityTransform_makeMatrix(s32);

void State_energycharger_onPreDraw(void *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x44), s8 *, 0x30) = 1;
    Model_setMatrix(M2C_FIELD(arg0, void **, 0x44), EntityTransform_makeMatrix(M2C_FIELD(arg0, s32 *, 0x14) + 0x660));
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x48), s8 *, 0x30) = 1;
    Model_setMatrix(M2C_FIELD(arg0, void **, 0x48), EntityTransform_makeMatrix(M2C_FIELD(arg0, s32 *, 0x14) + 0x660));
    Animator_setFirstTime(M2C_FIELD(M2C_FIELD(arg0, void **, 0x48), s32 *, 0xFC), M2C_FIELD(arg0, f32 *, 0x4C));
}
