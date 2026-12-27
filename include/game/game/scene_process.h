#ifndef GAME_GAME_SCENE_PROCESS_H
#define GAME_GAME_SCENE_PROCESS_H

#include "game/types.h"

/*
 * A part of the game that does something in every frame of a scene: the objects, the effects, the pause menu, a film. A scene
 * (the field, the title, the film mode) has a list of them. In each frame it goes through the whole list six times and calls one
 * method of every process each time, in this order (FieldScene_update for the field):
 *
 *     begin, update, draw, interact, step, end
 *
 * So all processes have finished update when the first one begins to draw. The order in the list is the order within a pass:
 * area_addProcesses (stage_load.h) has the one of the field. ProcessList_add adds a process to a list. Most processes are
 * single objects that stay when the scene ends; it only empties its list.
 *
 * A process overrides the methods that it needs; here they do nothing.
 *
 * The names of the methods are those of the sections of the time measurement that FieldFrameBegin opens: "update", "draw",
 * "interact", "step". The name of the class is not from the game. Table of virtual functions: 0x006A5AC0. C++ only.
 */
#ifdef __cplusplus
struct SceneProcess {
    virtual void begin() {}         /* 0x00 */
    virtual void end() {}           /* 0x04: called last, after step */
    virtual void update() {}        /* 0x08: prepare the picture (the objects: Entity::preDraw) */
    virtual void draw() {}          /* 0x0C */
    virtual void interact() {}      /* 0x10: objects act on each other (Entity::interact) */
    virtual void step() {}          /* 0x14: go on by one frame (the objects: Entity::update; menus) */
    virtual ~SceneProcess() {}      /* 0x18, 0x1C */
};
#endif

#endif
