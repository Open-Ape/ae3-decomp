#ifndef GAME_ENTITY_CHANGEAREAENTITY_H
#define GAME_ENTITY_CHANGEAREAENTITY_H

#include "game/entity.h"

/* A box that notices the player. */
struct ChangeAreaEntityBox {
    simd::Vector position, rotation, size;
};

/* An exit of the stage: who touches it goes to another area. 0x210 bytes. */
struct ChangeAreaEntity : Entity {
    u8 pad58[0x60 - 0x58];
    simd::Vector transform[4];      /* 0x60: place of box */
    void *source;                   /* 0xA0: placement of box */
    bool leaving;                   /* 0xA4: the player touches box */
    ChangeAreaEntityBox box;        /* 0xB0: shape 1 */
    ChangeAreaEntityBox preloadBox; /* 0xE0: shape 2, func_00255A4C gets nextArea at the first touch */
    simd::Octaword nextArea;        /* 0x110: "next_area_name" */
    simd::Octaword nextSpawn;       /* 0x130: "next_spawn_name" */
    simd::Octaword transmitterPlace; /* 0x150: "tag_transmitter", or empty */
    simd::Vector transmitterMatrix[4]; /* 0x170 */
    simd::Octaword untilTrigger;    /* 0x1B0: "until_trigger_name", closed until this trigger is on */
    s32 ticks;                      /* 0x1D0 */
    bool preloading;                /* 0x1D4 */
    u8 touched;                     /* 0x1D5: in this frame; as bool it changes the order of the stores in onTouch */
    s32 framesAway;                 /* 0x1D8: since the last touch */
    bool forceClear;                /* 0x1DC: "force_clear" */
    s32 transmitterType;            /* 0x1E0: 5 for "Transmitter::TYPE_BANANA", 3 for "Transmitter::TYPE_AREA" */
    void *visibility;               /* 0x1E4 */
    s32 messages[2];                /* 0x1E8: query("MessagePipe") */
    simd::Octaword bananaName;      /* 0x1F0: nextArea with "_b" behind it */

    ChangeAreaEntity();
    virtual ~ChangeAreaEntity() throw();
    virtual void *query(u128 part);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void preDraw();
    virtual void update();
};

#endif
