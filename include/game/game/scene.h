#ifndef GAME_GAME_SCENE_H
#define GAME_GAME_SCENE_H

/*
 * The scenes of the program: the title, an area of a stage, a film, Mesal Gear Solid, ... Exactly one runs at a time. The main loop calls
 * SceneSwitch_update for it once per frame, and the scene itself says which one comes next.
 *
 * Most scenes are a list of processes (scene_process.h), for which there is ProcessList.
 */

#include "game/game/scene_process.h"

#ifdef __cplusplus

/* What Scene::end returns: when the scene can be deleted and the next one begins. */
enum SceneEnd {
    SCENE_END_NOW = 0,
    SCENE_END_AFTER_DRAWING = 1,    /* waits until the graphics chip has drawn everything */
    SCENE_END_NEXT_FRAME = 2        /* any other number: one frame later, after the drawing */
};

struct Scene {
    Scene() : begun(false) {}

    bool begun;                     /* 0x04: begin was called */

    virtual void begin() = 0;       /* in its first frame: loads what it needs */
    virtual s32 end() = 0;          /* in its last frame; SceneEnd */
    virtual Scene *update() = 0;    /* every frame. Returns 0 to go on, or a new scene that follows */
    virtual ~Scene() {}
};

struct SceneSwitch {
    Scene *current, *next;
};

/* The processes of a scene, in the order in which they work. The list does not own them. */
struct ProcessVector {
    SceneProcess **first, **last, **end;    /* a vector of the C++ library */
};

struct ProcessList;

extern "C" {
void ProcessList_construct(ProcessList *self);
void ProcessList_destruct(ProcessList *self);
}

struct ProcessList {
    ProcessVector *processes;

    ProcessList() { ProcessList_construct(this); }
    ~ProcessList() { ProcessList_destruct(this); }
};

extern "C" {
extern SceneSwitch sceneSwitch;             /* the only one */

void SceneSwitch_update(SceneSwitch *self);
void SceneSwitch_finish(SceneSwitch *self); /* at the end of the program */

void ProcessList_add(ProcessList *self, SceneProcess *process);
void ProcessList_clear(ProcessList *self);

/* One method of every process. A scene calls them in this order: begin, update, draw, interact, step, end. */
void ProcessList_begin(ProcessList *self);
void ProcessList_end(ProcessList *self);
void ProcessList_update(ProcessList *self);
void ProcessList_draw(ProcessList *self);
void ProcessList_interact(ProcessList *self);
void ProcessList_step(ProcessList *self);
}

#endif

#endif
