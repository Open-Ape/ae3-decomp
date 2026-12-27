#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK Scene_deleteModel(s32, s32);
s32 getSceneManager();
s32 SceneManager_find(s32, QuadwordPair);
M2C_UNK EntityStateMachineHandle_destruct(void ***);
void MessagePipe_destruct(void *);
M2C_UNK HangerTrigger_destruct(void *);
extern void *Entity_vtable;
extern void *HangerEntity_vtable;
extern QuadwordPair D_00718950;

static inline __attribute__((always_inline)) void release_members(void *object)
{
    void ***temp_s0;
    void ***temp_s0_2;
    void **temp_t7;

    M2C_FIELD(object, void ***, 0) = &HangerEntity_vtable;
    temp_s0 = M2C_FIELD(object, void ****, 0x124);
    if (temp_s0 != NULL) {
        temp_t7 = *temp_s0;
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        _ZdlPv(temp_s0);
    }
    Scene_deleteModel(SceneManager_find(getSceneManager(), COPY_QUADWORD_PAIR(D_00718950)), M2C_FIELD(object, s32 *, 0x128));
    temp_s0_2 = M2C_FIELD(object, void ****, 0x158);
    if (temp_s0_2 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0_2);
        _ZdlPv(temp_s0_2);
    }
    MessagePipe_destruct(((u8 *)object + 0x1D0));
    HangerTrigger_destruct(((u8 *)object + 0x1A0));
    M2C_FIELD(object, void ***, 0) = &Entity_vtable;
}

void HangerEntity_destruct(void *object)
{
    release_members(object);
}

void HangerEntity_delete(void *object)
{
    release_members(object);
    _ZdlPv(object);
}
