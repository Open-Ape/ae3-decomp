#ifndef GAME_MONKEYS_FIRE_BREATH_H
#define GAME_MONKEYS_FIRE_BREATH_H

#include "game/monkeys/weapons.h"

namespace monkey {

/* An effect that goes on until it is ended. */
struct EffectHandle {
    s16 number, generation;     /* -1, -1: none */
};

/*
 * The monkey breathes fire (event_type "flame", a row of monkeyweapon.exdb): it turns to the enemy, takes a breath (anim_begin), and
 * breathes fire for shoot_length seconds (anim_loop). When the enemy goes to the side, it turns after them, up to swing_width degrees each
 * time (anim_reload). At last it closes its mouth (anim_end).
 *
 * The fire burns everything from 4 to 18 times shoot_spread in front of the mouth, 3 times shoot_spread wide, from 0.2 seconds after the
 * start on.
 */
struct FlameProcess : StepProcess<FlameProcess> {
    Task task;                  /* 0x10 */
    const WeaponConfig *config; /* 0x18 */
    Hit hit;                    /* 0x20: kind "flame", power 10; its direction and position are those of the mouth */
    MotionPlayer turning;       /* 0x70 */
    EffectHandle effect;        /* 0x98: the flame */
    s32 sound;                  /* 0x9C */
    f32 startAngle, endAngle;   /* 0xA0: while it turns */
    f32 time;                   /* 0xA8: seconds since the flame came out */

    FlameProcess(Body *body, const WeaponConfig *config);
    virtual ~FlameProcess();
    PASS_ON_TO_TASK
    virtual s32 update(StopWish stop);

    s32 turn(StopWish stop);
    s32 takeBreath(StopWish stop);
    s32 breathe(StopWish stop);
    s32 follow(StopWish stop);
    s32 end(StopWish stop);

    void moveFlame();
    void burn();
};                              /* 0xB0 */

extern "C" f32 monkey_wrapAngle(f32 angle);     /* an angle between -PI and PI that leads to the same direction */

}

#endif
