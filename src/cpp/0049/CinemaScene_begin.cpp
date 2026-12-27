#include "common.h"
#include "game/cinema/CinemaScene.h"

struct Name { s128 lo, hi; };

extern "C" {
void *_Znwj(unsigned);
void CinemaFiles_construct(void *);
void CinemaClock_construct(void *);
void cameraKeeper_construct(void *);
/* matching device: the definition takes no argument, the caller passes the new object. */
void castKeeper_construct(void *);
void studioKeeper_construct(void *);
void FilmList_construct(void *);
void captionKeeper_construct(void *);
/* matching device: the definition takes no argument, the caller passes one. */
void CinemaDebug_construct(void *);
void CinemaClock_init(void *);
void cameraKeeper_init(void *);
void _ZN10castKeeper4initEv(void *);
void studioKeeper_init(void *);
void FilmList_markAllEmpty(void *);
void FilmList_init(void *);
/* matching device: the definition takes no argument, the caller passes one. */
void captionKeeper_init(void *);
Name Octaword_fromText(const char *);
void stageSounds_loadForArea(Name);
void stageFiles_endPreload();
/* matching device: the definition takes no argument, the caller passes one. */
void MemoryManager_pushGroup(const char *);
/* matching device: the definition takes a u8; the caller passes a full word. */
void collisionWorld_create(s32);
void shadow_start(s32);
/* matching device: the definition takes a word pointer; the caller passes a string. */
void stageFiles_loadDirectory(const char *);
void *getSceneManager();
void *SceneManager_create(void *, void *);
bool spriteLayers_create(s32, s32, s32);
void *stageFiles_getDirectory();
void scene_loadFiles(void *);
void *collisionStep_get();
void ProcessList_add(void *, s32);
void *effectStep_get();
void textFiles_add(Name, void *, void *);
void *buttonHelp_getInstance(s32);
void ButtonHelp_reset(void *);
void *filmEffect_getInstance(s32);
void MemoryManager_walkUsed();
void *filmSave_getInstance(s32);
extern void *D_006318B4, *D_006318B8, *D_006318BC, *D_006318C0, *D_006318C4, *D_006318C8, *D_006318CC, *D_006318D0;
extern void *D_006A59F8, *D_006A5A9C, *D_006A5AA0, *D_006A5AA4, *D_006A5AA8, *D_006A5AAC, *D_006A5AB0, *D_006A5AB4;
extern const Name D_006C50F0;
extern const char D_006C5110[], D_006C5118[], D_006C5128[];
}


/* Create a subsystem, keep it as the owned pointer and publish it as the current instance. */
/* matching device: the owner address is taken before the allocation. */
#define INSTALL(owner, current, size, construct) \
    do { \
        void **slot = &owner; \
        void *object = _Znwj(size); \
        construct(object); \
        *slot = object; \
        if (object) \
            current = object; \
    } while (0)

/* Starts the game: allocation labels, subsystems and package list. */
extern "C" void CinemaScene_begin(CinemaScene *self)
{
    stageSounds_loadForArea(Octaword_fromText(D_006C5110));
    stageFiles_endPreload();
    MemoryManager_pushGroup(D_006C5118);
    collisionWorld_create(0);
    shadow_start(1);
    INSTALL(D_006318CC, D_006A5A9C, 0x14, CinemaFiles_construct);
    stageFiles_loadDirectory(D_006C5128);
    {
        Name name = D_006C50F0;
        SceneManager_create(getSceneManager(), &name);
    }
    spriteLayers_create(8, 0x20, 0);
    spriteLayers_create(0x1A, 0x20, 0);
    scene_loadFiles(stageFiles_getDirectory());
    ProcessList_add(self->list, (s32)collisionStep_get());
    ProcessList_add(self->list, (s32)self->first);
    ProcessList_add(self->list, (s32)self->second);
    ProcessList_add(self->list, (s32)effectStep_get());
    ProcessList_add(self->list, (s32)self->third);
    textFiles_add(Octaword_fromText(D_006C5110), 0, 0);
#ifdef VERSION_SCPS_15096
    INSTALL(D_006318C0, D_006A59F8, 0x38, CinemaClock_construct);
#else
    INSTALL(D_006318C0, D_006A59F8, 0x3C, CinemaClock_construct);
#endif
    CinemaClock_init(D_006318C0);
    INSTALL(D_006318B4, D_006A5AA0, 0x50, cameraKeeper_construct);
    cameraKeeper_init(D_006318B4);
    INSTALL(D_006318B8, D_006A5AA4, 0x100, castKeeper_construct);
    _ZN10castKeeper4initEv(D_006318B8);
    INSTALL(D_006318BC, D_006A5AA8, 0x14, studioKeeper_construct);
    studioKeeper_init(D_006318BC);
    INSTALL(D_006318C4, D_006A5AAC, 0x18, FilmList_construct);
    FilmList_markAllEmpty(D_006318C4);
    FilmList_init(D_006318C4);
    INSTALL(D_006318C8, D_006A5AB0, 4, captionKeeper_construct);
    captionKeeper_init(D_006318C8);
    ButtonHelp_reset(buttonHelp_getInstance(0));
    filmEffect_getInstance(0);
    MemoryManager_walkUsed();
    INSTALL(D_006318D0, D_006A5AB4, 0xA0, CinemaDebug_construct);
    filmSave_getInstance(0);
}
