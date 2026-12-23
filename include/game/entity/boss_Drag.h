#ifndef GAME_ENTITY_BOSS_DRAG_H
#define GAME_ENTITY_BOSS_DRAG_H

#include "game/entity.h"

struct boss_DragTarget {
    Entity *object;         /* read through func_0020B468: 0 once the object is gone */
    s32 generation;
};

/* Pushes another object, for example the player away from a boss, and removes itself afterwards (boss::Drag). */
struct boss_Drag : Entity {
    boss_DragTarget target; /* 0x58 */
    s32 mode;               /* 0x60: 0 moves the target by velocity, which gets smaller; 2 puts it at destination once */
    f32 time;               /* 0x64: seconds left */
    u8 pad68[8];
    simd::Vector velocity;  /* 0x70: per second */
    simd::Vector destination; /* 0x80 */

    boss_Drag(Entity *target, s32 mode, f32 time);
    virtual ~boss_Drag() throw();
    virtual void preDraw();
    virtual void interact();
};

#endif
