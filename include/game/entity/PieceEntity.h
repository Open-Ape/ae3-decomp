#ifndef GAME_ENTITY_PIECEENTITY_H
#define GAME_ENTITY_PIECEENTITY_H

#include "game/entity.h"

/* One flying piece. */
struct PiecePart {
    u8 pad00[0x60];             /* begins with its matrix */
    s32 alive;                  /* 0x60 */
    u8 pad64[0x1C];

    PiecePart();
};

/* The pieces of something that broke. It ends when no piece is left. */
struct PieceEntity : Entity {
    u32 count;                  /* 0x58 */
    PiecePart *parts;           /* 0x5C */
    s32 group;                  /* 0x60: given to func_00221180 when a piece is done */
    f32 height;                 /* 0x64 */
    u8 pad68[8];
    simd::Vector start;         /* 0x70 */

    PieceEntity(void *config, u128 from, u128 direction);
    virtual ~PieceEntity() throw();
    virtual void preDraw();
    virtual void update();
};                              /* 0x80 */

#endif
