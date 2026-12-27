#ifndef GAME_ENTITY_CONTROLLERENTITY_H
#define GAME_ENTITY_CONTROLLERENTITY_H

#include "game/entity.h"
#include "game/entity/parts.h"

struct EntityStateMachine;
struct ControllerEntityListener;

/* What the object is made from: the settings of new_ent("Controller", ...). 0x70 bytes. */
typedef struct ControllerEntitySettings {
    SimdOctaword f00;
    SimdOctaword name;            /* 0x20 */
    SimdOctaword state;           /* 0x40: "class_name" of its state, or empty */
    struct ControllerEntityListener *listener; /* 0x60: or 0 */
    b8 f64;                       /* 0x64: update calls ValueInterface_print for it */
} ControllerEntitySettings __attribute__((aligned(16)));

/* Has no model: a value and a trigger, which a state or a listener changes. 0x200 bytes. */
#ifdef __cplusplus
struct ControllerEntity : Entity {
#else
typedef struct ControllerEntity {
    ENTITY_FIELDS
#endif
#ifdef __cplusplus
    TriggerPart trigger;             /* 0x058 */
#else
    u8 trigger[0x18];
#endif
    struct EntityStateMachine *states;     /* 0x070 */
    u8 pad74[0x80 - 0x74];
    ControllerEntitySettings settings; /* 0x080 */
    struct ControllerEntityListener *listener; /* 0x0F0: settings.listener */
    s32 messages[2];                /* 0x0F4: query("MessagePipe") */
    u8 padFC[0x100 - 0xFC];
    u8 value[0xF0] __attribute__((aligned(16))); /* 0x100: query("ValueIfc") */
    struct ControllerEntity *owner;        /* 0x1F0: itself */
    u8 pad1F4[0x200 - 0x1F4];
#ifdef __cplusplus

    ControllerEntity(const ControllerEntitySettings &settings);
    virtual ~ControllerEntity() throw();
    virtual void *query(u128 part);
    virtual void preDraw();
    virtual void update();
};
#else
} ControllerEntity;
#endif

#endif
