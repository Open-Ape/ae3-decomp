#ifndef GAME_ENTITY_ENVSEHOLDERENTITY_H
#define GAME_ENTITY_ENVSEHOLDERENTITY_H

#include "game/entity.h"

/* Holds sounds of the surroundings; the messages "on" and "off" switch one of them. 0x90 bytes. */
#ifdef __cplusplus
struct EnvSeHolderEntity : Entity {
#else
typedef struct EnvSeHolderEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    SimdOctaword holderName;        /* 0x60: the name of the object */
    void *sounds;                   /* 0x80: query("iEnvSeHolder") gives the address */
    b8 started;                     /* 0x84: the first preDraw starts the sounds */
    s32 messages[2];                /* 0x88: query("MessagePipe") */
#ifdef __cplusplus

    EnvSeHolderEntity(const simd::Octaword &name);
    virtual ~EnvSeHolderEntity() throw();
    virtual void *query(u128 part);
    virtual void preDraw();
    virtual void update();
};
#else
} EnvSeHolderEntity;
#endif

#endif
