#include "common.h"
#include "m2c_macros.h"

void *Scene_findModel();
s32 getSceneManager();
s32 SceneManager_getFirst();
M2C_UNK Octaword_fromText();
extern M2C_UNK D_006C7F40;

/* Shows or hides the model of the audition room; most film screens hide it when they start. */
void studioKeeper_showAuditionRoom(s32 arg0, u8 arg1) {
    u8 sp[0x20];
    s32 temp_s1;

    temp_s1 = SceneManager_getFirst(getSceneManager());
    Octaword_fromText(sp, &D_006C7F40);
    M2C_FIELD(Scene_findModel(temp_s1, sp), s8 *, 0x30) = arg1;
}
