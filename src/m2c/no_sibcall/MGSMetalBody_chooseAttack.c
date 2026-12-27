#include "common.h"

typedef struct { u8 pad[0x244]; f32 f244; u8 pad2[0x28]; f32 f270; s32 h274; s32 h278; u8 pad3[0x10]; s32 h28C; } S;
extern f32 game_pictureTime;
s32 MGSMetalBody_tryDrillAttack(S *);
s32 mgsMetal_pickAttack(s32, s32, s32);
s32 MGSMetalBody_startChosenAttack(S *);

/* Decides on the next attack while the robot drives: by its remaining health, the distance of the player and chance,
 * never the same attack twice in a row. */
s32 MGSMetalBody_chooseAttack(S *p) {
    if (MGSMetalBody_tryDrillAttack(p)) {
        return 1;
    }
    p->f244 -= game_pictureTime * p->f270;
    if (p->f244 > 0.0f) {
        return 0;
    }
    p->h28C = mgsMetal_pickAttack(p->h278, p->h274, p->h28C);
    return MGSMetalBody_startChosenAttack(p);
}
