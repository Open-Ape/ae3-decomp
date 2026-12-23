#ifndef GAME_ENTITY_KEEPWATCHONENTITY_H
#define GAME_ENTITY_KEEPWATCHONENTITY_H

#include "game/entity.h"

/* What query("Trigger") returns: a switch with its own table. */
struct KeepWatchOnEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 value;              /* 0 at first; FogHandlerEntity_update blends by it */
    bool next;              /* preDraw copies it to on */
};

/* What the object is made from. 0x40 bytes. */
struct KeepWatchOnEntitySettings {
    simd::Octaword name;
    simd::Octaword target;  /* 0x20: name of the object to watch */
};

/* Watches another object: its trigger goes on when that one is dead or gone. 0xC0 bytes. */
struct KeepWatchOnEntity : Entity {
    u8 pad58[0x60 - 0x58];
    KeepWatchOnEntitySettings settings; /* 0x60 */
    KeepWatchOnEntityTrigger trigger;   /* 0xA0 */

    KeepWatchOnEntity();
    virtual ~KeepWatchOnEntity() throw();
    virtual void *query(u128 part);
    virtual void preDraw();
    virtual void update();
};

#endif
