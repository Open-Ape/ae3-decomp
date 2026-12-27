#include "common.h"
#include "m2c_macros.h"

void _ZdlPv(void *);
void cameraKeeper_destruct();
void cameraKeeper_exit();
void captionKeeper_destruct();
void captionKeeper_exit();
void castKeeper_destruct();
void castKeeper_exit();
void CinemaFiles_destruct();
void CinemaDebug_destruct();
void CinemaDebug_exit();
void FilmList_destruct();
void FilmList_exit();
void studioKeeper_destruct();
void studioKeeper_exit();
void CinemaClock_destruct();
void CinemaClock_exit();
/* Name is passed indirectly by the EE C++ ABI. */
void textFiles_remove(const void *);
void stageFiles_free();
void ***getSceneManager(void);
void SceneManager_remove();
void shadow_stop();
void spriteLayers_delete();
void collisionWorld_delete();
typedef struct { s128 a, b; } Name;
Name Octaword_fromText(const char *);
void MemoryManager_popGroup();
void MemoryManager_walkUsed();
M2C_UNK **buttonHelp_getInstance();
M2C_UNK **filmEffect_getInstance();
M2C_UNK **filmSave_getInstance();
extern void *D_006318B4;
extern void *D_006318B8;
extern void *D_006318BC;
extern void *D_006318C0;
extern void *D_006318C4;
extern void *D_006318C8;
extern void *D_006318CC;
extern void *D_006318D0;
extern const Name D_006C5180;
extern s8 D_006C51A0;

/* Ends the film mode: deletes all its objects and the scene and gives its files and memory back. */
s32 CinemaScene_end(void) {
    Name key;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *temp_s0_6;
    void *temp_s0_7;
    void *temp_s0_8;

    filmEffect_getInstance(1);
    buttonHelp_getInstance(1);
    filmSave_getInstance(1);
    cameraKeeper_exit(D_006318B4);
    temp_s0 = D_006318B4;
    if (temp_s0 != 0) {
        cameraKeeper_destruct(temp_s0);
        _ZdlPv(temp_s0);
    }
    castKeeper_exit(D_006318B8);
    temp_s0_2 = D_006318B8;
    if (temp_s0_2 != 0) {
        castKeeper_destruct(temp_s0_2);
        _ZdlPv(temp_s0_2);
    }
    studioKeeper_exit(D_006318BC);
    temp_s0_3 = D_006318BC;
    if (temp_s0_3 != 0) {
        studioKeeper_destruct(temp_s0_3);
        _ZdlPv(temp_s0_3);
    }
    CinemaClock_exit(D_006318C0);
    temp_s0_4 = D_006318C0;
    if (temp_s0_4 != 0) {
        CinemaClock_destruct(temp_s0_4);
        _ZdlPv(temp_s0_4);
    }
    FilmList_exit(D_006318C4);
    temp_s0_5 = D_006318C4;
    if (temp_s0_5 != 0) {
        FilmList_destruct(temp_s0_5);
        _ZdlPv(temp_s0_5);
    }
    captionKeeper_exit(D_006318C8);
    temp_s0_6 = D_006318C8;
    if (temp_s0_6 != 0) {
        captionKeeper_destruct(temp_s0_6);
        _ZdlPv(temp_s0_6);
    }
    CinemaDebug_exit(D_006318D0);
    temp_s0_7 = D_006318D0;
    if (temp_s0_7 != 0) {
        CinemaDebug_destruct(temp_s0_7);
        _ZdlPv(temp_s0_7);
    }
    key = Octaword_fromText((const char *)&D_006C51A0);
    textFiles_remove(&key);
    spriteLayers_delete(8);
    spriteLayers_delete(0x1A);
    shadow_stop();
    collisionWorld_delete();
    key = D_006C5180;
    SceneManager_remove(getSceneManager(), &key);
    temp_s0_8 = D_006318CC;
    if (temp_s0_8 != 0) {
        CinemaFiles_destruct(temp_s0_8);
        _ZdlPv(temp_s0_8);
    }
    stageFiles_free();
    MemoryManager_popGroup();
    MemoryManager_walkUsed();
    return 2;
}
