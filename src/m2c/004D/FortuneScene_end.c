#include "common.h"
#include "m2c_macros.h"

void textMemory_walkUsed();
void text_removeFile();
void textFiles_remove();
s32 FileReader_free();
void ** fileReader();
void *** getSceneManager();
void SceneManager_remove();
void Octaword_fromText();
void heap_doNothing();
extern M2C_UNK D_006DC8F0;
extern M2C_UNK D_006DC950;
typedef struct { s128 a,b; } Key;
extern Key D_006DC960;
extern M2C_UNK D_006DC980;

/* Deletes the task list of the fortune telling and gives back its texts and its 3D scene when the player leaves. */
s32 FortuneScene_end(void *arg0) {
    u8 sp[0x20] __attribute__((aligned(16)));
    void **temp_t7;

    temp_t7 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    heap_doNothing();
    textMemory_walkUsed();
    text_removeFile(&D_006DC950);
    Octaword_fromText(sp, &D_006DC8F0);
    textFiles_remove(sp);
    FileReader_free(fileReader(), &D_006DC980);
    *(Key *)sp = D_006DC960;
    SceneManager_remove(getSceneManager(), sp);
    return 1;
}
