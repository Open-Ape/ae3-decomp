#ifndef GAME_MONKEYS_CHARMED_H
#define GAME_MONKEYS_CHARMED_H

#include "game/monkeys/process.h"

namespace monkey {

/*
 * The monkey has seen the girl among the two players. Its eyes become hearts, it reels, and then it sways until something
 * wakes it up. A blow of the player cannot be parried in this state.
 */
struct CharmedProcess : StepProcess<CharmedProcess> {
    Task task;                  /* 0x10 */

    CharmedProcess(Body *body) : StepProcess<CharmedProcess>(body), task(0)
    {
        begin(&CharmedProcess::fallInLove);
        task.result = PROCESS_RUNS;
    }

    virtual s32 onHit(Entity *source, const Hit *hit);
    virtual void interact() { task.interact(); }
    virtual Parry *startParry(s32, Parry *) { return 0; }
    virtual s32 update(StopWish stop);

    s32 fallInLove(StopWish stop);
    s32 reel(StopWish stop);
    s32 sway(StopWish stop);
};

}

#endif
