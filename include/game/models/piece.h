#ifndef GAME_MODELS_PIECE_H
#define GAME_MODELS_PIECE_H

/*
 * Pieces of things that break: barrels, boxes, the figures of the mini game. PieceEntity_create throws up to eight models
 * away from a blow; they fall, slide, blink and are gone after less than a second. PieceEntity is the object of
 * the world that holds them.
 *
 * Two other things stand in the same source file: the way of a monkey through the areas of the stage
 * (game/models/area_path.h), and the pointer to the player.
 */

#include "game/types.h"
#include "game/entity.h"
#include "game/models/i3d.h"

/* What breaks, and into what. */
struct Breakage {
    s32 isRound;                /* 1: a barrel: the first piece is its top, all others come from its side at random angles
                                   0: a box, whose pieces have fixed places on its sides */
    u32 count;                  /* pieces; a box has places for eight */
    /* Models by name, 0 for none. Box: names[0] for the first three pieces, names[1] for the others. Round: names[0] for the
     * first; the others have names[1], every third of them names[2]. */
    const char *const *names;
    f32 size;                   /* length of an edge before matrix scales it */
    Matrix matrix;              /* where the thing stands, how it is turned and scaled */
};

struct Model;
struct Scene;

/* One flying piece: waits until delay is over, then falls and spins until lifeTime is over. Times are in seconds. */
struct Piece {
    Matrix matrix;              /* row[3] is its position; without the spin */
    simd::Vector velocity;      /* 0x40: per second */
    simd::Vector axis;          /* 0x50: it spins around this one */
    Model *model;               /* 0x60: 0 if there is none, or no longer */
    f32 delay;                  /* 0x64 */
    f32 lifeTime;               /* 0x68: what is left of it */
    f32 angle;                  /* 0x6C: radians */
    f32 spin;                   /* 0x70: radians per second */
};                              /* 0x80 */

/* The pieces of something that broke. It ends when no piece is left. Made by PieceEntity_create. */
struct PieceEntity : Entity {
    s32 count;                  /* 0x58 */
    Piece *pieces;              /* 0x5C */
    Scene *scene;               /* 0x60: the scene of the stage */
    f32 floor;                  /* 0x64: no piece falls below this height */
    simd::Vector origin;        /* 0x70: where the thing stood */

    PieceEntity(const Breakage *breakage, u128 from, u128 blow);
    virtual ~PieceEntity() throw();
    virtual void preDraw();
    virtual void update();
};                              /* 0x80 */

extern "C" {
/* Throws the pieces. from: where the blow comes from. blow: its direction; a longer vector throws harder. */
PieceEntity *PieceEntity_create(const Breakage *breakage, u128 from, u128 blow);

/* The object of the player, 0 while there is none. PlayerEntity and MGSPlayerEntity set it. */
Entity *getPlayer();
void setPlayer(Entity *player);
bool isPlayer(const Entity *entity);
}

#endif
