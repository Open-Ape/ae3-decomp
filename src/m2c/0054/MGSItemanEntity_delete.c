#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"
#include "game/entity/MGSItemanEntity.h"

void _ZdlPv(void *);
M2C_UNK Scene_deleteModel(s32, s32);
s32 getSceneManager();
s32 SceneManager_find(s32, QuadwordPair);
extern s32 D_00693A58;
extern M2C_UNK Entity_vtable;
extern M2C_UNK MGSItemanEntity_vtable;
extern QuadwordPair D_006FA820;

void MGSItemanEntity_delete(MGSItemanEntity *self) {
    void *temp_a0;
    void *temp_s2;
    void *var_s1;

    self->vtable = &MGSItemanEntity_vtable;
    temp_a0 = self->items;
    var_s1 = temp_a0;
    if (temp_a0 != NULL) {
        do {
            temp_s2 = M2C_FIELD(var_s1, void **, 0x20);
            if (var_s1 != NULL) {
                if (M2C_FIELD(var_s1, s32 *, 0x24) != 0) {
                    Scene_deleteModel(SceneManager_find(getSceneManager(), COPY_QUADWORD_PAIR(D_006FA820)), M2C_FIELD(var_s1, s32 *, 0x24));
                }
                _ZdlPv(var_s1);
            }
            var_s1 = temp_s2;
        } while (temp_s2 != NULL);
    }
    self->vtable = &Entity_vtable;
    D_00693A58 = ((D_00693A58 ^ (s32) self) == 0) ? 0 : D_00693A58;
    _ZdlPv(self);
}
