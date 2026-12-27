#include "common.h"
#include "m2c_macros.h"

f32 hugeSpecter_wrapAngle(f32);
f32 luaParam_getNumber(void *, f32);
M2C_UNK luaParam_setNamespace(s32);
f32 HugeSpecterEntity_getYawToPlayer(void *);
M2C_UNK HugeSpecterEntity_turnTo(void *, f32, f32);
extern M2C_UNK D_00718B08;
extern M2C_UNK D_00718C40;

void MovingDirState_onFirstUpdate(void *arg0) {
    f32 temp_f20;

    luaParam_setNamespace((s32) &D_00718B08);
    temp_f20 = HugeSpecterEntity_getYawToPlayer(M2C_FIELD(arg0, void **, 0x14));
    HugeSpecterEntity_turnTo(M2C_FIELD(arg0, void **, 0x14), hugeSpecter_wrapAngle(temp_f20 + luaParam_getNumber(&D_00718C40, 0.0f)), 0.01f);
}
