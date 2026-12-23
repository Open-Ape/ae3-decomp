#ifndef GAME_ENTITY_CONTROLLERENTITY_H
#define GAME_ENTITY_CONTROLLERENTITY_H

#include "game/entity.h"

struct EntityStateMachine;
struct ControllerEntityListener;

/* What query("Trigger") returns: a switch with its own table. */
struct ControllerEntityTrigger {
    const void *vtable;
    bool on;                        /* the state of this frame */
    s32 f08, f0C;                   /* both 9 at first */
    f32 time;
    bool next;                      /* preDraw copies it to on */
};

/* What the object is made from: the settings of new_ent("Controller", ...). 0x70 bytes. */
struct ControllerEntitySettings {
    simd::Octaword f00;
    simd::Octaword name;            /* 0x20 */
    simd::Octaword state;           /* 0x40: "class_name" of its state, or empty */
    ControllerEntityListener *listener; /* 0x60: or 0 */
    bool f64;                       /* 0x64: update calls func_0038A424 for it */
} __attribute__((aligned(16)));

/* Has no model: a value and a trigger, which a state or a listener changes. 0x200 bytes. */
struct ControllerEntity : Entity {
    ControllerEntityTrigger trigger; /* 0x058 */
    EntityStateMachine *states;     /* 0x070 */
    ControllerEntitySettings settings; /* 0x080 */
    ControllerEntityListener *listener; /* 0x0F0: settings.listener */
    s32 messages[2];                /* 0x0F4: query("MessagePipe") */
    u8 value[0xF0] __attribute__((aligned(16))); /* 0x100: query("ValueIfc") */
    ControllerEntity *owner;        /* 0x1F0: itself */

    ControllerEntity(const ControllerEntitySettings &settings);
    virtual ~ControllerEntity() throw();
    virtual void *query(u128 part);
    virtual void preDraw();
    virtual void update();
};

#endif
