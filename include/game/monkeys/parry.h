#ifndef GAME_MONKEYS_PARRY_H
#define GAME_MONKEYS_PARRY_H

#include "game/monkeys/monkey.h"
#include "game/monkeys/world.h"

namespace monkey {

/*
 * The monkey gets out of a blow. It turns to the place where it shall land, waits until the player has answered how the two
 * go past each other, and moves. If the player strikes again meanwhile, it begins anew.
 */
struct ParryProcess : StepProcess<ParryProcess> {
    Task task;                  /* 0x10 */
    Parry *parry;               /* 0x18 */
    ParryWay way;               /* 0x1C */
    MotionPlayer turning;       /* 0x20 */
    simd::Vector target;              /* 0x50: where it lands, on the ground */
    u16 **triangle;             /* 0x60: the triangle of the mesh there */
    f32 startAngle, endAngle;   /* 0x64 */

    ParryProcess(Body *body, Parry *parry);
    virtual s32 onHit(Entity *, const Hit *) { return HIT_WITHOUT_EFFECT; }
    virtual void interact() { task.interact(); }
    virtual Parry *startParry(s32, Parry *undecided) { return undecided; }
    virtual s32 update(StopWish stop)
    {
        s32 result = updateStep<ParryProcess>(step, this, task, stop);
        if (result)
            Puppet_clearContext(body->model);
        return result;
    }

    s32 beginTurn(StopWish stop);
    s32 turn(StopWish stop);
    s32 dodge(StopWish stop);
};

/* The monkey spins round its club and then strikes back. */
struct CounterProcess : StepProcess<CounterProcess> {
    Task task;                  /* 0x10 */
    ParryWay way;               /* 0x18: PARRY_COUNTER or PARRY_COUNTER_MAD */

    CounterProcess(Body *body, const ParryWay &way) : task(0)
    {
        this->body = body;
        begin(&CounterProcess::spin);
        this->way = way;
        task.result = PROCESS_RUNS;
    }

    virtual s32 onHit(Entity *, const Hit *) { return HIT_WITHOUT_EFFECT; }
    virtual void interact() { task.interact(); }
    virtual Parry *startParry(s32, Parry *undecided) { return undecided; }
    virtual s32 update(StopWish stop);

    s32 spin(StopWish stop);
    s32 strike(StopWish stop);
};

}

#endif
