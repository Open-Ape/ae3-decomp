#ifndef GAME_ENTITY_ALERTTRIGGERENTITY_H
#define GAME_ENTITY_ALERTTRIGGERENTITY_H

#include "game/entity.h"

/* What query("Trigger") returns: a switch with its own table. */
struct AlertTriggerEntityTrigger {
    const void *vtable;
    bool on;                /* the state of this frame */
    s32 f08, f0C;           /* both 9 at first */
    f32 time;
    bool next;              /* preDraw copies it to on */
};

/* A switch that is on while func_002EB150 gives 2 or 3. 0xA0 bytes. */
struct AlertTriggerEntity : Entity {
    u8 pad58[0x60 - 0x58];
    simd::Octaword triggerName;         /* 0x60 */
    AlertTriggerEntityTrigger trigger;  /* 0x80 */

    AlertTriggerEntity();
    virtual ~AlertTriggerEntity() throw();
    virtual void *query(u128 part);
    virtual void preDraw();
    virtual void update();
};

#endif
