#ifndef GAME_ENEMIES_HIT_LEVEL_STATES_H
#define GAME_ENEMIES_HIT_LEVEL_STATES_H

#include "game/enemies/state_machine.h"

/*
 * How an enemy that a monkey rides takes hits: whether a hit only flashes, makes it flinch or knocks it down. The four of them
 * (zak_pow_nrm, zak_srb_nrm, zak_ape_ufo, zak_zou) have such a machine beside the one of their states; its process counts the hits.
 * The power of a hit chooses the event: 14 and more heavyHit, 5 and more mediumHit, less lightHit. While the enemy is protected no
 * hit makes it flinch, but hits that follow each other within half a second are added up, and more than 10 knock it down. When the
 * motion of the damage is over the enemy sends recover.
 *
 * What each class here is for: state_machine.h. The names of the states and events are ours.
 */
namespace enemy {
namespace hit_level {

enum StateId {
    STATE_READY = 1,
    STATE_FLINCHING = 2,
    STATE_KNOCKED_DOWN = 3
};

enum Event {
    EVENT_HEAVY_HIT = 1,
    EVENT_RECOVER = 2,
    EVENT_MEDIUM_HIT = 3,
    EVENT_LIGHT_HIT = 4
};

struct Process;
struct State;
struct Machine;
struct Tracer;

/* What a transition can leave behind: a method of the process that runs when the new state has been entered. */
typedef void (Process::*After)(Machine *machine);

/*
 * The enemy itself: the data are in the class below this one, the functions that do nothing are here.
 * The states call them: one for each state and pass, one when a state begins, and some when an event arrives.
 */
struct Process {
    virtual s32 updateReady(Machine *machine) { return 0; }                 /* 0x00 */
    virtual s32 updateFlinching(Machine *machine) { return 0; }             /* 0x04 */
    virtual s32 updateKnockedDown(Machine *machine) { return 0; }           /* 0x08 */
    virtual const char *getName() { return ""; }                            /* 0x0C */
    virtual void onUnhandled(s32 state, s32 event) {}                       /* 0x10 */
    virtual s32 addHit(Machine *machine) { return 0; }                      /* 0x14 */
    virtual s32 enterReady(Machine *machine) { return 0; }                  /* 0x18 */
    virtual s32 canFlinch(Machine *machine) { return 0; }                   /* 0x1C */
    virtual s32 isOverLimit(Machine *machine) { return 0; }                 /* 0x20 */
    virtual s32 enterFlinching(Machine *machine) { return 0; }              /* 0x24 */
    virtual s32 enterKnockedDown(Machine *machine) { return 0; }            /* 0x28 */
    virtual s32 update(Machine *machine) { return 0; }                      /* 0x2C */
    virtual ~Process() throw() {}                /* 0x30, 0x34 */
};

/* Is told about every event and every change of the state, and could forbid them. This one does nothing. */
struct Tracer {
    virtual bool mayEnter(Machine *machine, s32 from, s32 to);
    virtual void entered(Machine *machine, s32 from, s32 to, bool done) {}
    virtual bool mayDispatch(Machine *machine, s32 state, s32 event) { return true; }
    virtual void dispatched(Machine *machine, s32 state, s32 event, bool allowed, bool handled) {}
};

struct Machine {
    Process *process;
    State *state;
    Tracer *tracer;     /* never 0 */

    Machine() throw() : process(0)
    {
        setTracer(0);
        State *&present = state;    /* matching device: the address of the member before its value. */
        present = initialState();
    }

    static State *initialState();                /* Ready */
    void setTracer(Tracer *tracer);              /* 0: none */
    /* Enters a state. A state that only chooses is asked for the next one until one can stay. 0: stay in the present one. */
    bool enter(State *next);
    /* Hands an event to the present state; false if it does not know it. */
    bool dispatch(s32 event);
    Process *getProcess() { return process; }

    /* One for each event; dispatch finds them in a table. */
    bool none(After *after) { return false; }
    bool heavyHit(After *after);
    bool recover(After *after);
    bool mediumHit(After *after);
    bool lightHit(After *after);
};

/* The state of an enemy: an object without data. Each function of a pass and of an event is handed the machine and its process. */
struct State {
    virtual void enter(Machine *machine, Process *process) = 0;
    virtual void exit(Machine *machine, Process *process) {}
    virtual s32 getId() = 0;
    /* A state in which nothing can stay: choose says at once which one follows. */
    virtual bool isChoice() { return false; }
    virtual State *choose(Machine *machine, Process *process) { return 0; }
    virtual s32 update(Machine *machine, Process *process) = 0;

    /* The events. What a state does not know is reported to the process and changes nothing. */
    virtual State *heavyHit(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_HEAVY_HIT); }
    virtual State *recover(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_RECOVER); }
    virtual State *mediumHit(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_MEDIUM_HIT); }
    virtual State *lightHit(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_LIGHT_HIT); }

    State *unhandled(Process *process, bool *handled, s32 event)
    {
        *handled = false;
        process->onUnhandled(getId(), event);
        return 0;
    }
    /* Ends this state and goes to another one. */
    template <class Next> State *leaveFor(Machine *machine, Process *process)
    {
        exit(machine, process);
        return stateObject<State, Next>();
    }
};

struct Ready;
struct Flinching;
struct KnockedDown;

struct Ready : State {
    virtual void enter(Machine *machine, Process *process) { process->enterReady(machine); }
    virtual s32 getId() { return STATE_READY; }
    virtual s32 update(Machine *machine, Process *process) { return process->updateReady(machine); }
    virtual State *heavyHit(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->addHit(machine);
        if (process->canFlinch(machine))
            return leaveFor<KnockedDown>(machine, process);
        return 0;
    }
    virtual State *mediumHit(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->addHit(machine);
        if (process->canFlinch(machine))
            return leaveFor<Flinching>(machine, process);
        return 0;
    }
    virtual State *lightHit(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->addHit(machine);
        if (process->isOverLimit(machine))
            return leaveFor<KnockedDown>(machine, process);
        return 0;
    }
};

struct Flinching : State {
    virtual void enter(Machine *machine, Process *process) { process->enterFlinching(machine); }
    virtual s32 getId() { return STATE_FLINCHING; }
    virtual s32 update(Machine *machine, Process *process) { return process->updateFlinching(machine); }
    virtual State *heavyHit(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->addHit(machine);
        if (process->isOverLimit(machine))
            return leaveFor<KnockedDown>(machine, process);
        return 0;
    }
    virtual State *recover(Machine *machine, Process *process, bool *handled, After *after) { exit(machine, process); return Machine::initialState(); }
    virtual State *mediumHit(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->addHit(machine);
        if (process->isOverLimit(machine))
            return leaveFor<KnockedDown>(machine, process);
        return 0;
    }
    virtual State *lightHit(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->addHit(machine);
        if (process->isOverLimit(machine))
            return leaveFor<KnockedDown>(machine, process);
        return 0;
    }
};

struct KnockedDown : State {
    virtual void enter(Machine *machine, Process *process) { process->enterKnockedDown(machine); }
    virtual s32 getId() { return STATE_KNOCKED_DOWN; }
    virtual s32 update(Machine *machine, Process *process) { return process->updateKnockedDown(machine); }
    virtual State *heavyHit(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->addHit(machine);
        if (process->isOverLimit(machine))
            return leaveFor<KnockedDown>(machine, process);
        return 0;
    }
    virtual State *recover(Machine *machine, Process *process, bool *handled, After *after) { exit(machine, process); return Machine::initialState(); }
    virtual State *mediumHit(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->addHit(machine);
        if (process->isOverLimit(machine))
            return leaveFor<KnockedDown>(machine, process);
        return 0;
    }
    virtual State *lightHit(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->addHit(machine);
        if (process->isOverLimit(machine))
            return leaveFor<KnockedDown>(machine, process);
        return 0;
    }
};

} // namespace hit_level
} // namespace enemy

#endif
