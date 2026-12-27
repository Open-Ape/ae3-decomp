#ifndef GAME_ENTITY_TEXSCROLLENTITY_H
#define GAME_ENTITY_TEXSCROLLENTITY_H

#include "game/entity.h"

/* Scrolls a texture. 0xF0 bytes. */
#ifdef __cplusplus
struct TexScrollEntity : Entity {
#else
typedef struct TexScrollEntity {
    ENTITY_FIELDS
#endif
    void *target;                   /* 0x58: what Scene_findModel finds for targetName */
    u8 pad5C[0x60 - 0x5C];
    SimdOctaword targetName;        /* 0x60 */
    SimdOctaword f80;
    SimdOctaword type;              /* 0xA0: "scroll_advertise" stops at each quarter */
    SimdVector offset;              /* 0xC0: x and y stay between -1 and 1 */
    SimdVector speed;               /* 0xD0 */
    f32 delay;                      /* 0xE0: frames until it moves on */
    u8 padE4[0xF0 - 0xE4];
#ifdef __cplusplus

    TexScrollEntity();
    virtual ~TexScrollEntity() throw();
    virtual void preDraw();
    virtual void update();
};
#else
} TexScrollEntity;
#endif

#endif
