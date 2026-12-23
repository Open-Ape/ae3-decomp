#ifndef GAME_ENTITY_MGSBIKKURIMANENTITY_H
#define GAME_ENTITY_MGSBIKKURIMANENTITY_H

#include "game/entity.h"

struct MGSBikkuriManMark {
    s16 id;                     /* below 0 when unused */
    s16 type;                   /* -1 when free, 0 or 1 */
    u8 pad4[0x1C];
    simd::Vector matrix[4];     /* 0x20 */
    u8 pad60[0x60];
};

/* Draws up to 16 marks of two types. Size 0xC80. */
struct MGSBikkuriManEntity : Entity {
    u8 pad58[8];
    MGSBikkuriManMark marks[16]; /* 0x60 */
    s32 iC60;
    void *context;              /* 0xC64 */
    void *counts;               /* 0xC68 */
    u64 *packet;                /* 0xC6C: end of the packet that is being built, or 0 */
    s32 textures[2];            /* 0xC70 */

    MGSBikkuriManEntity();
    virtual ~MGSBikkuriManEntity() throw();
    virtual void draw();
    virtual void update();
};

#endif
