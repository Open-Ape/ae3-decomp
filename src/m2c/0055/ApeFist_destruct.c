#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

void _ZdlPv(void *);
M2C_UNK text_removeFile(M2C_UNK *);
M2C_UNK FileReader_free(s32, M2C_UNK *);
s32 fileReader();
M2C_UNK PackDirectory_destruct(void *);
M2C_UNK MenuMusic_destruct(void *);
M2C_UNK TaskList_destruct_base(void *);
M2C_UNK MonkeyDB_destruct(void *);
M2C_UNK MonkeyPacks_destruct(void *);
M2C_UNK sceneCollision_deleteAll(void);
s32 getSceneManager();
M2C_UNK SceneManager_create(s32, const QuadwordPair *);
M2C_UNK SceneManager_remove(s32, const QuadwordPair *);
extern void *D_0064968C;
extern M2C_UNK ApeFist_vtable;
extern M2C_UNK D_00701550;
extern QuadwordPair D_00701700;
extern QuadwordPair D_00701720;
extern M2C_UNK D_00701740;

static inline __attribute__((always_inline)) void release_members(void *object)
{
    QuadwordPair key;
    void **temp_a0;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;

    M2C_FIELD(object, M2C_UNK **, 0) = &ApeFist_vtable;
    temp_a0 = M2C_FIELD(object, void ***, 0x240);
    if (temp_a0 != NULL) {
        M2C_FIELD(*temp_a0, void (**)(void **), 4)(temp_a0);
    }
    if (M2C_FIELD(object, void **, 0x254) != NULL) {
        sceneCollision_deleteAll();
        temp_s0 = M2C_FIELD(object, void **, 0x254);
        if (temp_s0 != NULL) {
            PackDirectory_destruct(temp_s0);
            _ZdlPv(temp_s0);
        }
        M2C_FIELD(object, void **, 0x254) = NULL;
        SceneManager_remove(getSceneManager(), (key = D_00701700, &key));
        SceneManager_create(getSceneManager(), (key = D_00701720, &key));
    }
    text_removeFile(&D_00701550);
    FileReader_free(fileReader(), &D_00701740);
    temp_s0_2 = D_0064968C;
    if (temp_s0_2 != NULL) {
        MonkeyDB_destruct(temp_s0_2);
        _ZdlPv(temp_s0_2);
    }
    D_0064968C = NULL;
    temp_s0_3 = M2C_FIELD(object, void **, 0x244);
    if (temp_s0_3 != NULL) {
        MonkeyPacks_destruct(temp_s0_3);
        _ZdlPv(temp_s0_3);
    }
    MenuMusic_destruct(object + 0x260);
    TaskList_destruct_base(object);
}

/* Ends the minigame Ape Fist: deletes the open screen, the arena, the monkey book data and texts, the loaded monkey
 * models and the music. */
void ApeFist_destruct(void *object)
{
    release_members(object);
}

/* Ends the minigame Ape Fist like the destructor and frees its memory. */
void ApeFist_delete(void *object)
{
    release_members(object);
    _ZdlPv(object);
}
