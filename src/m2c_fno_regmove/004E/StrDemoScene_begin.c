#include "common.h"
#include "name_compare.h"
#include "game/demos/StrDemoScene.h"

typedef struct { s128 a, b; } Name;

void *_Znwj(u32);
void ProcessList_add(void *, s32);
void **effectStep_get(void);
s32 music_prepare(void *, s32);
s32 cameras_initialize(void);
void **cameras_getProcess(void);
s32 strDemo_showsBothHeroes(const char *);
s32 strDemo_isCommanderDemo(const char *);
s32 strDemo_isMesalGearDemo(const char *);
s32 strDemo_getMusicMode(const char *);
void *demoStreams_getTask(void);
s32 StaticDataBuffer_load(s32, void *, s32);
void stageFiles_loadDirectory(s32 *);
void stageFiles_load(const char *);
void *stageFiles_getDirectory(void);
void stageFiles_endPreload(void);
s32 scene_loadFiles(void *);
void screenFade_create(void);
void screenFade_delete(void);
void screenFade_showBars(u8);
void screenFade_fromLast(f32);
void realTimeDemo_load(s32, s32);
void realTimeDemo_markBgmStarted(void);
s32 Scene_addDefaultLights(s32);
void ***getSceneManager(void);
void *SceneManager_create(void *, void *);
s32 SceneManager_getFirst(void ****);
void shadow_start(s32);
void DemoHeroModels_construct(void **);
void strDemo_getStageAndHero(void *, void *);
s32 strncmp(const char *, const char *, u32);
extern s32 playerDataBuffer;
extern const Name D_006E6EA0;
extern const char D_006E6EC0[], D_006E6EC8[];
extern s32 D_006E6ED0, D_006E6EE0;

/* The lookup at 004F0850 clears two consecutive names in its output. */
/* matching device: -fno-regmove keeps the lookup key in s0. */
void StrDemoScene_begin(StrDemoScene *self)
{
    Name names[3];
    char *name;
    void *list;
    s32 empty;
    s8 found;
    u32 count;
    s32 mode;

    self->state = 0;
    self->frames = 0;
    name = &self->unknown_10;
    /* matching device: keep the name address available across the reset. */
    while (0) {}
    stageFiles_endPreload();

    Name *key = &names[1];
    /* matching device: form the key address before the upper half of the default name address. */
    register const Name *base asm("t7");
    __asm__("lui %0,%%hi(D_006E6EA0)" : "=r"(base) : "r"(key));
    const Name *source;
    /* matching device: keep the complete address for the second quadword. */
    __asm__("addiu %0,%1,%%lo(D_006E6EA0)" : "=r"(source) : "r"(base));
    /* matching device: reuse the upper address register and fold the displacement into lq. */
    register s128 first asm("t7");
    __asm__("lq %0,%%lo(D_006E6EA0)(%1)" : "=r"(first) : "r"(base) : "memory");
    names[0].a = first;
    names[0].b = source->b;
    SceneManager_create(getSceneManager(), names);
    Scene_addDefaultLights(SceneManager_getFirst((void ****)getSceneManager()));
    strDemo_getStageAndHero(key, name);

    empty = 0;
    if (emptyName(key->a))
        empty = emptyName(key->b) != 0;
    found = empty ^ 1;
    *(s8 *)&self->active = found;
    if (found) {
        stageFiles_load((const char *)key);
        scene_loadFiles(stageFiles_getDirectory());
        music_prepare(key, 0);
        if (strDemo_showsBothHeroes(name)) {
            void *object = _Znwj(8);
            DemoHeroModels_construct(object);
            self->unknown_38 = object;
        } else {
            StaticDataBuffer_load(playerDataBuffer, &names[2], 0);
        }
    } else {
        if (strDemo_isCommanderDemo(name))
            stageFiles_loadDirectory(&D_006E6ED0);
        else if (strDemo_isMesalGearDemo(name))
            stageFiles_loadDirectory(&D_006E6EE0);
        Scene_addDefaultLights(SceneManager_getFirst((void ****)getSceneManager()));
    }

    list = self->group;
    cameras_initialize();
    ProcessList_add(list, (s32)demoStreams_getTask());
    ProcessList_add(list, (s32)cameras_getProcess());
    ProcessList_add(list, (s32)effectStep_get());
    screenFade_delete();
    screenFade_create();
    screenFade_fromLast(10000.0f);
    screenFade_showBars(0);
    realTimeDemo_load((s32)name, 1);
    count = strDemo_getMusicMode(name);
    self->unknown_44 = count;
    if (count < 2U)
        realTimeDemo_markBgmStarted();

    mode = strDemo_isMesalGearDemo(name);
    mode = strncmp(name, D_006E6EC0, 4) == 0 ? 1 : mode;
    shadow_start(strncmp(name, D_006E6EC8, 4) == 0 ? 1 : mode);
}
