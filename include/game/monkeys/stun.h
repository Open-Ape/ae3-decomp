#ifndef GAME_MONKEYS_STUN_H
#define GAME_MONKEYS_STUN_H

#include "game/monkeys/monkey.h"
#include "game/monkeys/world.h"

namespace monkey {

/* How a blow throws a monkey back. */
enum KnockStrength {
    KNOCK_LIGHT = 0,            /* a step: dmg_sf_anim from the front, dmg_sb_anim from behind */
    KNOCK_DOWN = 1,             /* it falls: dmg_lf_anim, dmg_lb_anim */
    KNOCK_LOW = 2               /* its legs are hit: ape_nrm_dmgs_low_b, it stays where it is */
};

/*
 * A blow throws the monkey back, up to 10 units, slower and slower until the first mark of the motion. It turns so that it
 * flies straight backwards or forwards. After KNOCK_DOWN it stays on the ground for a while.
 */
struct KnockProcess : Process {
    Body *body;                 /* 0x04 */
    u128 direction;             /* 0x10: where the blow goes; 0: nowhere, it stays where it is */
    s32 strength;               /* 0x20: KnockStrength */
    bool byCostume;             /* 0x24: a light blow of a player who is the cowboy or the kung-fu fighter: motions of its own, and the
                                   next blow counts at once */
    f32 lying;                  /* 0x28: how many seconds it stays on the ground */
    MotionPlayer motion;        /* 0x2C */
    void *step;                 /* 0x54: for monkeyPuppet_keepHeadOffWall */
    u8 pad58[0x60 - 0x58];
    u128 start, end;            /* 0x60: from here to there */
    u16 **triangle;             /* 0x80: the triangle of the mesh at the end */

    inline KnockProcess(Body *body, u128 direction, s32 strength, f32 lying) NOT_INLINED;
    virtual s32 onHit(Entity *, const Hit *) { return byCostume ? HIT_UNDECIDED : HIT_WITHOUT_EFFECT; }
    virtual void interact() {}
    virtual Parry *startParry(s32, Parry *) { return 0; }
    virtual s32 update(StopWish stop);

    const simd::Octaword *chooseMotion();
};                              /* 0x90 */

/* The monkey is dizzy: stars round its head for so many seconds, then it shakes its head and is awake again. */
struct DizzyProcess : StepProcess<DizzyProcess> {
    MotionPlayer motion;        /* 0x10 */
    s32 sound;                  /* 0x38: of the stars, 0 for none */
    f32 remaining;              /* 0x3C: seconds */

    DizzyProcess(Body *body, f32 seconds);
    virtual ~DizzyProcess();
    virtual s32 onHit(Entity *source, const Hit *hit);
    virtual void interact() {}
    virtual Parry *startParry(s32, Parry *) { return 0; }
    virtual s32 update(StopWish stop);

    s32 stagger(StopWish stop);
    s32 seeStars(StopWish stop);
    s32 wakeUp(StopWish stop);
};                              /* 0x40 */

/* What the hit was, as far as the monkey needs it. */
struct StunProcess : Process {
    Body *body;                 /* 0x04 */
    Task task;                  /* 0x08 */
    u128 direction;             /* 0x10: of the hit */
    u128 kind;                  /* 0x20: "low", "bullet", ... */
    f32 power;                  /* 0x30 */

    virtual s32 onHit(Entity *source, const Hit *hit) { return task.onHit(source, hit); }
    virtual void interact() {}
    virtual Parry *startParry(s32, Parry *) { return 0; }
    virtual s32 update(StopWish stop);

    void loseGadget();
};                              /* 0x40 */

/* The ground is gone, or an explosion has thrown the monkey into the air: it falls. */
struct FallProcess : Process {
    typedef s32 (FallProcess::*Step)(StopWish stop);

    Body *body;                 /* 0x04 */
    u8 stuns;                   /* 0x08: 1: when it has landed it sees stars until somebody hits it */
    Step step;                  /* 0x0C */
    Task task;                  /* 0x14 */
    s32 sound;                  /* 0x1C */
    bool wasHit;                /* 0x20 */
    Hit hit;                    /* 0x30: the one that wakes it up */

    FallProcess(Body *body, u8 stuns);
    virtual ~FallProcess();
    virtual s32 onHit(Entity *source, const Hit *hit);
    virtual void interact() { task.interact(); }
    virtual Parry *startParry(s32, Parry *) { return 0; }
    virtual s32 update(StopWish stop);

    void begin(Step first) { step = first; }
    Step change(Step next) { return step = next; }
    bool isAt(const Step &other) const { return step == other; }
    s32 fall(StopWish stop);
    s32 seeStars(StopWish stop);
    s32 flyAway(StopWish stop);
};                              /* 0x80 */

extern "C" {
/* A blow from a direction: a step back, or it falls down. */
Process *monkeyProcess_createFlinch(Body *body, u128 direction);
Process *monkeyProcess_createKnockDown(Body *body, u128 direction);
/* Dizzy for so many seconds. */
Process *monkeyProcess_createDizzy(Body *body, f32 seconds);
/* What a hit does to a monkey: by its stamina it steps back, falls or is dizzy. */
Process *monkeyProcess_createStun(Body *body, const Hit *hit);
/* Falls to the ground below, or into water. stuns: 1: it is dizzy after that, until somebody hits it. */
Process *monkeyProcess_createFall(Body *body, u8 stuns);
}

}

#endif
