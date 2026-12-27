#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***fileReader())(M2C_UNK, s128 *, M2C_UNK);
M2C_UNK (***MemoryManager_allocate(s32, M2C_UNK *, M2C_UNK *))(M2C_UNK);
M2C_UNK MemoryPool_construct(void *, M2C_UNK, M2C_UNK, M2C_UNK);
M2C_UNK (***Float4Keys_copyNew(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK))(M2C_UNK);
M2C_UNK (***PoseKeys_copyNewRange(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK))(M2C_UNK);
M2C_UNK (***CamSwitchKeys_copyNew(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK))(M2C_UNK);
M2C_UNK vector_reserve_ZonePoint(void *, M2C_UNK);
M2C_UNK vector_reserve_SceneZone(void *, M2C_UNK);
M2C_UNK (***LightRegionVector_copyRange(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), M2C_UNK))(M2C_UNK);
M2C_UNK (***AmbientVector_copyRange(M2C_UNK (***)(M2C_UNK), M2C_UNK (***)(M2C_UNK), s32, M2C_UNK))(M2C_UNK);
M2C_UNK (***HemiSphLightVector_allocateCopy(M2C_UNK (***)(M2C_UNK), void *))(M2C_UNK);
extern M2C_UNK (*Scene_Ambient_vtable)(M2C_UNK **);

/* Prepares the empty inner object of the zones of a scene with room for 8 zones and 2 points. */
void SceneZonesImpl_construct(void *arg0) {
    u8 sp[0x20];
    void *var_s0;
    void *var_s1;

    M2C_FIELD(arg0, s32 *, 0) = 0;
    var_s0 = arg0;
    M2C_FIELD(var_s0, s32 *, 4) = 0;
    M2C_FIELD(var_s0, s32 *, 8) = 0;
    M2C_FIELD(var_s0, s32 *, 0xC) = 0;
    var_s1 = var_s0 + 0xC;
    M2C_FIELD(var_s0, s32 *, 0x10) = 0;
    M2C_FIELD(var_s0, s32 *, 0x14) = 0;
    MemoryPool_construct(arg0 + 0x18, 0xB0, 8, 0);
    M2C_FIELD(var_s0, s8 *, 0x28) = 0;
    vector_reserve_ZonePoint(var_s0, 2);
    vector_reserve_SceneZone(var_s1, 8);
}
