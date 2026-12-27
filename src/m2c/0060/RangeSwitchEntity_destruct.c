#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK MotionEventSlots_destruct(void *);
M2C_UNK Scene_deleteModel(s32, s32);
s32 getSceneManager();
s32 SceneManager_find(s32, const QuadwordPair *);
M2C_UNK EvInterface_destruct(void *);
M2C_UNK EntityStateMachineHandle_destruct(void *);
void MessagePipe_destruct(void *);
M2C_UNK EntitySwitches_destruct(void *);
M2C_UNK SnapPlayer_destruct(void *);
M2C_UNK TrapShadow_destruct(void *);
M2C_UNK RangeSwitchTrigger_destruct(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK RangeSwitchEntity_vtable;
extern QuadwordPair D_0071B970;

static inline __attribute__((always_inline)) void release_members(void *object)
{
    QuadwordPair key;
    void **temp_a0;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;

    M2C_FIELD(object, M2C_UNK **, 0) = &RangeSwitchEntity_vtable;
    temp_s0 = M2C_FIELD(object, void **, 0x8C4);
    if (temp_s0 != NULL) {
        SnapPlayer_destruct(temp_s0);
        _ZdlPv(temp_s0);
    }
    temp_a0 = M2C_FIELD(object, void ***, 0x8C0);
    if (temp_a0 != NULL) {
        M2C_FIELD(*temp_a0, void (**)(void **), 4)(temp_a0);
    }
    temp_s0_2 = M2C_FIELD(object, void **, 0x8BC);
    if (temp_s0_2 != NULL) {
        TrapShadow_destruct(temp_s0_2);
        _ZdlPv(temp_s0_2);
    }
    if (M2C_FIELD(object, s32 *, 0x64C) != 0) {
        Scene_deleteModel(SceneManager_find(getSceneManager(), (key = D_0071B970, &key)), M2C_FIELD(object, s32 *, 0x64C));
    }
    temp_s0_3 = M2C_FIELD(object, void **, 0x644);
    if (temp_s0_3 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0_3);
        _ZdlPv(temp_s0_3);
    }
    temp_s0_4 = M2C_FIELD(object, void **, 0x640);
    if (temp_s0_4 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0_4);
        _ZdlPv(temp_s0_4);
    }
    temp_s0_5 = M2C_FIELD(object, void **, 0x648);
    if (temp_s0_5 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0_5);
        _ZdlPv(temp_s0_5);
    }
    EntitySwitches_destruct(object + 0x8C8);
    EvInterface_destruct(object + 0x8B4);
    MotionEventSlots_destruct(object + 0x870);
    MessagePipe_destruct(object + 0x864);
    RangeSwitchTrigger_destruct(object + 0x5F0);
    M2C_FIELD(object, M2C_UNK **, 0) = &Entity_vtable;
}

void RangeSwitchEntity_destruct(void *object)
{
    release_members(object);
}

void RangeSwitchEntity_delete(void *object)
{
    release_members(object);
    _ZdlPv(object);
}
