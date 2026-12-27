#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

M2C_UNK Scene_deleteModel(s32, s32);
s32 getSceneManager();
s32 SceneManager_find(s32, QuadwordPair);
extern QuadwordPair D_00707B90;

/* Removes the model of the gadget from the hand of the monkey, when the monkey goes away or throws the gadget away. */
void MonkeyGadget_destruct(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 8) != 0) {
        Scene_deleteModel(SceneManager_find(getSceneManager(), COPY_QUADWORD_PAIR(D_00707B90)), M2C_FIELD(arg0, s32 *, 8));
    }
}
