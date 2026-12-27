#ifndef GAME_ENTITY_PIECEENTITY_H
#define GAME_ENTITY_PIECEENTITY_H

#include "game/entity.h"

#ifdef __cplusplus
/* One flying piece. */
struct PiecePart {
    u8 pad00[0x60];             /* begins with its matrix */
    s32 alive;                  /* 0x60 */
    u8 pad64[0x1C];

    PiecePart();
};
#endif

/* The pieces of something that broke. It ends when no piece is left. */
#ifdef __cplusplus
struct PieceEntity : Entity {
#else
typedef struct PieceEntity {
    ENTITY_FIELDS
#endif
    u32 count;                  /* 0x58 */
    struct PiecePart *parts;           /* 0x5C */
    s32 group;                  /* 0x60: given to Piece_removeModel when a piece is done */
    f32 height;                 /* 0x64 */
    u8 pad68[0x70 - 0x68];
    SimdVector start;           /* 0x70 */
#ifdef __cplusplus

    PieceEntity(void *config, u128 from, u128 direction);
    virtual ~PieceEntity() throw();
    virtual void preDraw();
    virtual void update();
};
#else
} PieceEntity;
#endif
                             /* 0x80 */

#endif
