#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK Scene_deleteModel(s32, s32);
s32 getSceneManager();
s32 SceneManager_find(s32, const QuadwordPair *);
M2C_UNK DamageRecord_destruct(void ***);
M2C_UNK TrapShadow_destruct(void ***);
extern void *Entity_vtable;
extern M2C_UNK boss_ColorFlashBase_vtable;
extern void *BarrelEntity_vtable;
extern QuadwordPair D_00715D30;

static inline __attribute__((always_inline)) void release_members(void *object)
{
    QuadwordPair key;
    void ***temp_s0;
    void ***temp_s0_2;
    void ***temp_s0_3;
    void **temp_a0;

    M2C_FIELD(object, void ***, 0) = &BarrelEntity_vtable;
    temp_s0 = M2C_FIELD(object, void ****, 0x27C);
    if (temp_s0 != NULL) {
        DamageRecord_destruct(temp_s0);
        _ZdlPv(temp_s0);
        M2C_FIELD(object, void ****, 0x27C) = NULL;
    }
    temp_s0_2 = M2C_FIELD(object, void ****, 0x278);
    if (temp_s0_2 != NULL) {
        TrapShadow_destruct(temp_s0_2);
        _ZdlPv(temp_s0_2);
    }
    if (M2C_FIELD(object, s32 *, 0x1EC) != 0) {
        Scene_deleteModel(SceneManager_find(getSceneManager(), (key = D_00715D30, &key)), M2C_FIELD(object, s32 *, 0x1EC));
    }
    temp_s0_3 = M2C_FIELD(object, void ****, 0x154);
    if (temp_s0_3 != NULL) {
        temp_a0 = *temp_s0_3;
        if (temp_a0 != NULL) {
            M2C_FIELD(*temp_a0, void (**)(void **), 4)(temp_a0);
        }
        _ZdlPv(temp_s0_3);
    }
    M2C_FIELD(object, M2C_UNK **, 0x290) = &boss_ColorFlashBase_vtable;
    M2C_FIELD(object, void ***, 0) = &Entity_vtable;
}

void BarrelEntity_destruct(void *object)
{
    release_members(object);
}

void BarrelEntity_delete(void *object)
{
    release_members(object);
    _ZdlPv(object);
}
