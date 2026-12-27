#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK Scene_deleteModel(s32, s32);
s32 getSceneManager();
s32 SceneManager_find(s32, QuadwordPair);
M2C_UNK EntityModelData_destruct(s32 *);
extern QuadwordPair D_0071A020;

/* Copy of the destructor for derived classes; removes the model from the scene and frees the inner data; nobody calls
 * it. */
void EntityModel_destruct_base(s32 **arg0) {
    s32 *temp_s0;

    Scene_deleteModel(SceneManager_find(getSceneManager(), COPY_QUADWORD_PAIR(D_0071A020)), **arg0);
    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        EntityModelData_destruct(temp_s0);
        _ZdlPv(temp_s0);
    }
}
