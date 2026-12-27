#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK Scene_deleteModel(s32, s32);
s32 getSceneManager();
s32 SceneManager_find(s32, QuadwordPair);
M2C_UNK TrapBlut_destruct(void *);
extern M2C_UNK BreakableFragment_vtable;
extern M2C_UNK EntityOwnedEffect_vtable;
extern QuadwordPair D_007166B0;

/* Destroys a fragment of a broken object with its model and frees its memory. */
void BreakableFragment_delete(void *arg0) {
    void *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &BreakableFragment_vtable;
    temp_s0 = M2C_FIELD(arg0, void **, 0xC8);
    if (temp_s0 != NULL) {
        TrapBlut_destruct(temp_s0);
        _ZdlPv(temp_s0);
    }
    if (M2C_FIELD(arg0, s32 *, 0xC0) != 0) {
        Scene_deleteModel(SceneManager_find(getSceneManager(), COPY_QUADWORD_PAIR(D_007166B0)), M2C_FIELD(arg0, s32 *, 0xC0));
    }
    M2C_FIELD(arg0, M2C_UNK **, 0) = &EntityOwnedEffect_vtable;
    _ZdlPv(arg0);
}
