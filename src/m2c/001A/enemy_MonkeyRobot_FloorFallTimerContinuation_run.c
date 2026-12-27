#include "common.h"

typedef struct { u128 q[2]; } L;
typedef struct { u8 pad[0x40]; u128 q40; } Y;
typedef struct { u8 pad[0x48]; Y *y; } X;
extern L D_006D47A0;
void srb_playSound(L *, u128, f32);

/* Plays the floor collapse sound at the robot's position when the floor timer fires. */
void enemy_MonkeyRobot_FloorFallTimerContinuation_run(void *a, void *b, X *x) {
    u128 v = x->y->q40;
    L l = D_006D47A0;
    srb_playSound(&l, v, 1.0f);
}
