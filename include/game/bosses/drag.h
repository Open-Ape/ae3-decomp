#ifndef GAME_BOSSES_DRAG_H
#define GAME_BOSSES_DRAG_H

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/entity.h"
#include "game/bosses/entity_handle.h"

/* What a boss_Drag does with its target. */
enum boss_DragMode {
    DRAG_PUSH = 0,          /* moves it with velocity, which gets smaller until time is over */
    DRAG_NOTHING = 1,       /* only waits until time is over */
    DRAG_PLACE = 2          /* puts it at destination, once */
};

/*
 * Moves another object, mostly the player away from a boss, and removes itself afterwards (boss::Drag). The bosses create one
 * for each push, for 0.2 to 2 seconds; the constructor stands with the inline functions of the pink boss. The target must have
 * a part with the name "force", which does the moving (so walls probably still stop the target). 0x90 bytes.
 */
struct boss_Drag : Entity {
    EntityHandle target;    /* 0x58 */
    s32 mode;               /* 0x60: boss_DragMode */
    f32 time;               /* 0x64: seconds left; 0 for no end */
    u8 pad68[8];
    simd::Vector velocity;  /* 0x70: units of length per second */
    simd::Vector destination; /* 0x80 */

    boss_Drag(Entity *target, s32 mode, f32 time);
    virtual ~boss_Drag() throw();
    virtual void preDraw();
    virtual void interact();
};

#endif
