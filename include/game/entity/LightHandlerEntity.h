#ifndef GAME_ENTITY_LIGHTHANDLERENTITY_H
#define GAME_ENTITY_LIGHTHANDLERENTITY_H

#include "game/entity.h"

/* What the object is made from. 0xF0 bytes. */
typedef struct LightHandlerEntitySettings {
    SimdOctaword name;
    SimdOctaword colors[4];   /* 0x20: names of two pairs of light settings, one pair for each light */
    SimdOctaword lights[2];   /* 0xA0: names of the lights */
    u8 padE0[0xF0 - 0xE0];
} LightHandlerEntitySettings;

/* The settings of a light, from the "iLightHolder" of the stage. */
typedef struct LightHandlerEntityColor {
    SimdOctaword name;
    SimdVector color, direction;
    SimdVector f40;
} LightHandlerEntityColor;

/* A value that runs to a target (ValueInterface_update moves it on). */
typedef struct LightHandlerEntityBlend {
    u8 pad00[0x60];
    SimdVector target, speed, value;  /* 0x60 */
    u8 pad90[0xF0 - 0x90];
} LightHandlerEntityBlend;

/* Blends two lights of the stage between two settings each. 0x3C0 bytes. */
#ifdef __cplusplus
struct LightHandlerEntity : Entity {
#else
typedef struct LightHandlerEntity {
    ENTITY_FIELDS
#endif
    u8 pad58[0x60 - 0x58];
    LightHandlerEntitySettings settings;    /* 0x60 */
    u8 started;                             /* 0x150 */
    u8 pad151[0x160 - 0x151];
    LightHandlerEntityColor firstColors[2]; /* 0x160 */
    LightHandlerEntityColor secondColors[2]; /* 0x200 */
    void *first, *second;                   /* 0x2A0: the lights; the second has no direction */
    u8 pad2A8[0x2B0 - 0x2A8];
    LightHandlerEntityBlend blend;          /* 0x2B0: query("ValueIfc"); x is the part of the second setting of a pair */
    struct LightHandlerEntity *owner;              /* 0x3A0: itself */
    u8 pad3A4[0x3B0 - 0x3A4];
    f32 time;                               /* 0x3B0 */
    u8 pad3B4[0x3C0 - 0x3B4];
#ifdef __cplusplus

    LightHandlerEntity();
    virtual ~LightHandlerEntity() throw();
    virtual void *query(u128 part);
    virtual void preDraw();
    virtual void update();
};
#else
} LightHandlerEntity;
#endif

#endif
