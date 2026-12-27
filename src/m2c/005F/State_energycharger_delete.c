#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK Scene_deleteModel(s32, s32);
s32 getSceneManager();
s32 SceneManager_find(s32, QuadwordPair);
M2C_UNK EntityState_destruct_base(void *);
M2C_UNK EntityStateMachineHandle_destruct(void *);
extern M2C_UNK State_energycharger_vtable;
extern QuadwordPair D_0071B400;
extern QuadwordPair D_0071B420;

void State_energycharger_delete(void *arg0) {
    void *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &State_energycharger_vtable;
    temp_s0 = M2C_FIELD(arg0, void **, 0x40);
    if (temp_s0 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0);
        _ZdlPv(temp_s0);
    }
    if (M2C_FIELD(arg0, s32 *, 0x44) != 0) {
        Scene_deleteModel(SceneManager_find(getSceneManager(), COPY_QUADWORD_PAIR(D_0071B400)), M2C_FIELD(arg0, s32 *, 0x44));
    }
    if (M2C_FIELD(arg0, s32 *, 0x48) != 0) {
        Scene_deleteModel(SceneManager_find(getSceneManager(), COPY_QUADWORD_PAIR(D_0071B420)), M2C_FIELD(arg0, s32 *, 0x48));
    }
    EntityState_destruct_base(arg0);
    _ZdlPv(arg0);
}
