#ifndef GAME_ENTITY_TEXSCROLLENTITY_H
#define GAME_ENTITY_TEXSCROLLENTITY_H

#include "game/entity.h"

/* Scrolls a texture. 0xF0 bytes. */
struct TexScrollEntity : Entity {
    void *target;                   /* 0x58: what func_00280190 finds for targetName */
    simd::Octaword targetName;      /* 0x60 */
    simd::Octaword f80;
    simd::Octaword type;            /* 0xA0: "scroll_advertise" stops at each quarter */
    simd::Vector offset;            /* 0xC0: x and y stay between -1 and 1 */
    simd::Vector speed;             /* 0xD0 */
    f32 delay;                      /* 0xE0: frames until it moves on */

    TexScrollEntity();
    virtual ~TexScrollEntity() throw();
    virtual void preDraw();
    virtual void update();
};

#endif
