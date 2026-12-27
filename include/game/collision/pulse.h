#ifndef GAME_COLLISION_PULSE_H
#define GAME_COLLISION_PULSE_H

/*
 * A value that beats once in a second and turns slowly. The owner keeps one, starts it when it is made and updates it in every
 * frame. A hit lets it turn fast for one and a half seconds.
 *
 *   enemies            turn and scale one bone of their model by angle and scale (Zenmai_preDraw)
 *   bosses             fade the colors of their weak points by beat (boss_Weak_doUpdate, boss_WeakPointGoli2_doUpdate)
 *
 * It has nothing to do with collisions. It is here because its functions stand in front of those of the tree of boxes.
 */

#include "common.h"

enum PulseState {
    PULSE_OFF = 0,      /* angle and scale stay as they are */
    PULSE_BEATING = 1,  /* turns once in 3 seconds and grows to 1.5 times its size once in a second */
    PULSE_HIT = 2       /* for 1.5 seconds: 6 turns in a second, and one beat to twice its size at the beginning */
};

/* 0x14 bytes. */
struct Pulse {
    s32 state;          /* 0x00: PulseState */
    f32 angle;          /* 0x04: in radians, -pi to pi */
    f32 scale;          /* 0x08: 1 at rest */
    f32 beat;           /* 0x0C: the height of the beat, 0 to 1 */
    f32 time;           /* 0x10: seconds since the beat or the hit began */
};

extern "C" {
void Pulse_construct(Pulse *self);      /* switched off; nobody calls it, the owners have it in line */
void Pulse_stop(Pulse *self);           /* nobody calls it */
void Pulse_start(Pulse *self);
void Pulse_onHit(Pulse *self);          /* does nothing while it is switched off */
void Pulse_update(Pulse *self);         /* once in each frame */
}

#endif
