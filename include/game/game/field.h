#ifndef GAME_GAME_FIELD_H
#define GAME_GAME_FIELD_H

/*
 * Two scenes (scene.h): the field, which is an area of a stage with everything in it, and "game over".
 *
 * Each area is a scene of its own. When the player goes through a door, the script of the stage makes the scene for the next
 * area with one of the functions create...Scene and gives it to the present scene (FieldHandle_setNextScene), which ends some
 * frames later, when no file is being read any more.
 */

#include "game/types.h"

#ifdef __cplusplus
#include "game/game/scene.h"
#include "game/screen/menu_parts.h"
#include "game/screen/layout_set.h"

/* How the player comes into the area. */
enum FieldEntry {
    ENTRY_AT_TAG = 0,               /* at the place spawnTag */
    ENTRY_NEW_STAGE = 1,            /* at the beginning of a stage; spawnTag is empty */
    ENTRY_SAME_TAG = 2              /* the value "player_spawn_tag" of the area stays as it is */
};

/* What a FieldScene is made with. */
struct FieldStart {
    simd::Octaword area;            /* 0x00 */
    simd::Octaword spawnTag;        /* 0x20: name of the place where the player appears */
    bool newStage;                  /* 0x40: a stage begins, not only another area of the same */
    s32 entry;                      /* 0x44: FieldEntry */
    s32 mode;                       /* 0x48: GameMode, for a new stage */
};                                  /* 0x50 */

struct FieldScene;
struct FieldHandle;

extern "C" void FieldHandle_construct(FieldHandle *self, FieldScene *scene);

/* The scene as the scripts of the stage know it: all they can do is end it. */
struct FieldHandle {
    FieldScene *scene;

    FieldHandle(FieldScene *owner) { FieldHandle_construct(this, owner); }
};

/* Counts the frames of the scene (class in the area menus, original file language_select). */
struct FieldTimer {
    f32 unknown_00;
};

struct FieldScene : Scene {
    FieldStart start;               /* 0x10 */
    FieldHandle handle;             /* 0x60: for the scripts */
    ProcessList processes;          /* 0x64 */
    Scene *nextScene;               /* 0x68: set by the scripts when the scene shall end */
    s32 framesToEnd;                /* 0x6C: frames after the last file was read */
    bool restarts;                  /* 0x70: set by FieldHandle_restart */
    FieldTimer timer;               /* 0x74 */

    FieldScene(const FieldStart &start);
    virtual void begin();
    virtual s32 end();
    virtual Scene *update();
    virtual ~FieldScene();
};                                  /* 0x80 */

/* The processes of the scene "game over". They stand around those of others in its list and measure the time. */
struct GameOverBegin : SceneProcess {
    virtual void begin();
    virtual void end();
    virtual void update();
    virtual void draw();
    virtual void step();
    virtual ~GameOverBegin();
};

struct GameOverMiddle : SceneProcess {
    virtual void update();
    virtual void draw();
    virtual void step();
    virtual ~GameOverMiddle();
};

struct GameOverEnd : SceneProcess {
    virtual void update();
    virtual void draw();
    virtual void step();
    virtual ~GameOverEnd();
};

struct GameOverMenu;

struct GameOverScene : Scene {
    ProcessList processes;          /* 0x08 */
    GameOverBegin beginProcess;     /* 0x0C */
    GameOverMiddle middleProcess;   /* 0x10 */
    GameOverEnd endProcess;         /* 0x14 */
    s32 unknown_18;
    GameOverMenu *menu;             /* 0x1C */

    GameOverScene();
    virtual void begin();
    virtual s32 end();
    virtual Scene *update();
    virtual ~GameOverScene();
};                                  /* 0x20 */

extern "C" {
/* New scenes. The names are those of an area and of a place in it. */
Scene *createStageScene(const simd::Octaword *area, s32 mode);
Scene *createStageSceneAt(const simd::Octaword *area, const simd::Octaword *spawnTag);
Scene *createAreaScene(const simd::Octaword *area, const simd::Octaword *spawnTag);
Scene *createAreaSceneAgain(const simd::Octaword *area);        /* nobody calls it */
Scene *createGameOverScene();

void FieldHandle_setNextScene(FieldHandle *self, Scene *scene);
void FieldHandle_restart(FieldHandle *self);                    /* nobody calls it */

/* The angle of the direction (x, y): 0 for x alone, a quarter turn for y alone. -pi to pi. */
f32 arcTangent(f32 x, f32 y);
}

#endif

#endif
