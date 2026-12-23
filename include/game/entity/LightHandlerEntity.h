#ifndef GAME_ENTITY_LIGHTHANDLERENTITY_H
#define GAME_ENTITY_LIGHTHANDLERENTITY_H

#include "game/entity.h"

/* What the object is made from. 0xF0 bytes. */
struct LightHandlerEntitySettings {
    simd::Octaword name;
    simd::Octaword colors[4];   /* 0x20: names of two pairs of light settings, one pair for each light */
    simd::Octaword lights[2];   /* 0xA0: names of the lights */
    u8 padE0[0xF0 - 0xE0];
};

/* The settings of a light, from the "iLightHolder" of the stage. */
struct LightHandlerEntityColor {
    simd::Octaword name;
    simd::Vector color, direction;
    simd::Vector f40;
};

/* A value that runs to a target (func_0038A084 moves it on). */
struct LightHandlerEntityBlend {
    u8 pad00[0x60];
    simd::Vector target, speed, value;  /* 0x60 */
    u8 pad90[0xF0 - 0x90];
};

/* Blends two lights of the stage between two settings each. 0x3C0 bytes. */
struct LightHandlerEntity : Entity {
    u8 pad58[0x60 - 0x58];
    LightHandlerEntitySettings settings;    /* 0x60 */
    u8 started;                             /* 0x150 */
    LightHandlerEntityColor firstColors[2]; /* 0x160 */
    LightHandlerEntityColor secondColors[2]; /* 0x200 */
    void *first, *second;                   /* 0x2A0: the lights; the second has no direction */
    LightHandlerEntityBlend blend;          /* 0x2B0: query("ValueIfc"); x is the part of the second setting of a pair */
    LightHandlerEntity *owner;              /* 0x3A0: itself */
    u8 pad3A4[0x3B0 - 0x3A4];
    f32 time;                               /* 0x3B0 */

    LightHandlerEntity();
    virtual ~LightHandlerEntity() throw();
    virtual void *query(u128 part);
    virtual void preDraw();
    virtual void update();
};

#endif
