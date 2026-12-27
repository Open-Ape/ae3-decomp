#ifndef GAME_ENEMIES_LOOSE_PART_H
#define GAME_ENEMIES_LOOSE_PART_H

#include "game/enemies/enemy_matrix.h"
#include "game/enemies/puppet.h"

/*
 * The parts into which a large machine breaks when it is destroyed. Each part is a node of its model. Until then it moves with the
 * motion; from then on it falls, jumps and rolls by itself, and the node follows it, until it vanishes.
 *
 * A part moves like a ball of twelve points, the corners of an icosahedron. Each point remembers how far it moved in the last
 * frame, and moves as far in the next one; then all are pulled back to their distances from each other. So the ball also turns.
 */
struct PartBall {
    struct Point {
        simd::Vector position;          /* from the center */
        simd::Vector movement;          /* in the last frame */
    };

    Point points[12];                   /* 0x000 */
    simd::Vector center;                /* 0x180 */
    simd::Vector previousCenter;        /* 0x190 */
    simd::Vector plane;                 /* 0x1A0: the ground or the wall that it touched last */
    f32 radius;                         /* 0x1B0 */
    f32 distances[3];                   /* 0x1B4: between two points: neighbors, the next ones, opposite ones */
    const simd::Vector *corners[3];     /* 0x1C0: three of the points */
    s16 contacts;                       /* 0x1CC: how many times a point was in the ground */
    s16 turns;                          /* 0x1CE: how many times it changed its direction sharply */
};                                      /* 0x1D0 */

struct LoosePart {
    enum { CONTACTS_UNTIL_GONE = 30 };  /* so many contacts, then it no longer moves and is no longer drawn */

    PartBall ball;                      /* 0x000 */
    Puppet *puppet;                     /* 0x1D0: 0 for a part that the model does not have */
    s32 node;                           /* 0x1D4 */
    const u128 *shape;                  /* 0x1D8: the ball around the part in the space of the node: center, and as w the radius */
    bool isLoose;                       /* 0x1DC */
};                                      /* 0x1E0 */

extern "C" {
/* The part comes off: the ball begins where the node is now. */
void LoosePart_release(LoosePart *self);
/* After the motion: puts the node where the ball is, or makes it as small as a point. */
void LoosePart_preDraw(LoosePart *self);
/* Moves the ball. */
void LoosePart_update(LoosePart *self);
}

#endif
