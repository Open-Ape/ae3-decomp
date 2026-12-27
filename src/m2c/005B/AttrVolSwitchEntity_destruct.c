#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK EntityHandle_destruct(void *);
M2C_UNK attrVolumes_removeSource(void **);
M2C_UNK Scene_deleteModel(s32, s32);
s32 getSceneManager();
s32 SceneManager_find(s32, const QuadwordPair *);
M2C_UNK EntityStateMachineHandle_destruct(void *);
void MessagePipe_destruct(void *);
M2C_UNK AttrVolSwitchTrigger_destruct(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK AttrVolSwitchEntity_vtable;
extern QuadwordPair D_007159A0;

static inline __attribute__((always_inline)) void release_members(void *object)
{
    QuadwordPair key;
    void **temp_t7;
    void **temp_t7_2;
    void *temp_s0;

    M2C_FIELD(object, M2C_UNK **, 0) = &AttrVolSwitchEntity_vtable;
    attrVolumes_removeSource(M2C_FIELD(object, void ***, 0x46C));
    temp_t7 = M2C_FIELD(object, void ***, 0x46C);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 0xC)(temp_t7);
    }
    temp_s0 = M2C_FIELD(object, void **, 0x468);
    if (temp_s0 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0);
        _ZdlPv(temp_s0);
    }
    Scene_deleteModel(SceneManager_find(getSceneManager(), (key = D_007159A0, &key)), M2C_FIELD(object, s32 *, 0x230));
    temp_t7_2 = M2C_FIELD(object, void ***, 0xA0);
    if (temp_t7_2 != NULL) {
        M2C_FIELD(*temp_t7_2, void (**)(void **), 0xC)(temp_t7_2);
    }
    MessagePipe_destruct(object + 0x478);
    EntityHandle_destruct(object + 0x460);
    AttrVolSwitchTrigger_destruct(object + 0x58);
    M2C_FIELD(object, M2C_UNK **, 0) = &Entity_vtable;
}

void AttrVolSwitchEntity_destruct(void *object)
{
    release_members(object);
}

void AttrVolSwitchEntity_delete(void *object)
{
    release_members(object);
    _ZdlPv(object);
}
