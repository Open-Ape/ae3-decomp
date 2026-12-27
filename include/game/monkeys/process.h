#ifndef GAME_MONKEYS_PROCESS_H
#define GAME_MONKEYS_PROCESS_H

#include "game/entity.h"

/*
 * What a monkey does is a tree of processes. The table of a monkey names the first one in its column base_process
 * ("default", "outlaw", "santa", ...; monkeyProcess_createBase makes it). It decides what to do next and starts another
 * process for it: to flee, to dance, to attack. That one starts smaller ones again, down to "play this motion" and "turn
 * round". In each frame the monkey updates its first process, and each process the one that it has started.
 *
 * "Process" is the game's own word: base_process here, enemy::zak_srb_nrm::BaseProcess with the enemies.
 */
namespace monkey {

/* matching device: the compiler would build a function that is as short as these into its only caller. */
#define NOT_INLINED __attribute__((noinline))

struct Body;
struct Parry;

/* What the update of a process says. */
enum ProcessResult {
    PROCESS_RUNS = 0,
    PROCESS_STOPPED = 1,    /* it gave way to the wish to stop */
    PROCESS_DONE = 2        /* it came to its end */
};

/* What a process says to a hit. */
enum HitAnswer {
    HIT_UNDECIDED = 0,      /* the process above decides */
    HIT_TAKEN = 1,          /* it costs stamina */
    HIT_THROWN_BACK = 2,    /* the shot flies back to where it came from */
    HIT_WITHOUT_EFFECT = 3
};

/*
 * The wish of the process above that this one ends: soon, or now. Most processes give way to both, between two of the
 * processes they start. One that plays a motion gives way only to "now".
 */
struct StopWish {
    s32 bits;

    StopWish(bool soon, bool now);
};

/* Macros, because the game has no function for them. */
#define WANTS_STOP(stop) (((stop).bits & 1) == 1 || (((stop).bits >> 1) & 1))
#define WANTS_STOP_NOW(stop) (((stop).bits >> 1) & 1)

struct Process {
    virtual ~Process() {}
    /* 0x08: the monkey was hit. HitAnswer */
    virtual s32 onHit(Entity *source, const Hit *hit) = 0;
    /* 0x0C: in Entity::interact, before the update */
    virtual void interact() = 0;
    /* 0x10: the player strikes with the net or the club. A process that dodges returns a new Parry, one that cannot returns
     * 0, one that leaves it to the process above returns undecided. */
    virtual Parry *startParry(s32 gadget, Parry *undecided) = 0;
    /* 0x14: one frame. ProcessResult */
    virtual s32 update(StopWish stop) = 0;
};

/* A process that a process has started, and what its update said last. */
struct Task {
    Process *process;
    ProcessResult result;

    Task() : process(0), result(PROCESS_RUNS) {}
    explicit Task(Process *first) : process(first) {}
    /* For a constructor that empties it later. */
    enum Later { LATER };
    explicit Task(Later) {}
    ~Task() { delete process; }

    void start(Process *next)
    {
        delete process;
        process = next;
    }

    /* What a process passes on to the one that it has started. */
    s32 onHit(Entity *source, const Hit *hit) { return process ? process->onHit(source, hit) : HIT_UNDECIDED; }
    void interact()
    {
        if (process)
            process->interact();
    }
    Parry *startParry(s32 gadget, Parry *undecided)
    {
        return process ? process->startParry(gadget, undecided) : undecided;
    }
};

extern "C" {
/* Calls update, and counts in D_00696C98 how deep the processes are nested. */
s32 monkeyProcess_update(Process *self, StopWish stop);
/* Updates the process of a task, with the wish of the process above and with two wishes of its own. Not 0 when it has ended:
 * it is deleted then, and result says how it ended. */
s32 monkeyTask_update(Task *self, StopWish stop, bool soon, bool now);
/* Task::start as a function; the compiler calls it in a few places. */
void monkeyTask_start(Task *self, Process *next);
}

/*
 * Many processes have steps: member functions of which the current one is called in each frame. A step starts its task when
 * none runs, and when that has ended it changes to the next step and updates the process again, so that no frame is lost:
 *
 *     change(&Class::next);
 *     return monkeyProcess_update(this, stop);
 */
template <class P> struct StepProcess : Process {
    typedef s32 (P::*Step)(StopWish stop);

    Body *body;                 /* 0x04 */
    Step step;                  /* 0x08 */

    StepProcess() {}
    StepProcess(Body *body) : body(body) {}
    StepProcess(Body *body, Step first) : body(body), step(first) {}
    void begin(Step first) { step = first; }
    Step change(Step next) { return step = next; }
    bool isAt(const Step &other) const { return step == other; }
    bool isNotAt(const Step &other) const { return step != other; }
};

template <class P> static inline s32 callStep(typename P::Step &step, P *self, StopWish stop)
{
    return (self->*step)(stop);
}

/* The step as an object with a function of its own. Some classes change it in this way: then the address of the step is
 * calculated first. */
template <class P> struct StepHolder {
    typename P::Step step;

    typename P::Step change(typename P::Step next) { return step = next; }
};

/* Between two tasks the process gives way to the wish to stop. */
template <class P> s32 updateStep(typename P::Step &step, P *self, const Task &task, StopWish stop)
{
    if (!task.process && WANTS_STOP(stop))
        return PROCESS_STOPPED;
    return callStep<P>(step, self, stop);
}

}

#endif
