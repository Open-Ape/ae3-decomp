#ifndef GAME_ENEMIES_ELEPHANT_STATES_H
#define GAME_ENEMIES_ELEPHANT_STATES_H

#include "game/enemies/state_machine.h"

/*
 * The states of the elephants zak_zou_nrm and zak_zou_man.
 *
 * What each class here is for: state_machine.h. The names of the states and events are the original ones, from the tables of the tracer.
 */
namespace enemy {
namespace zak_zou {

enum StateId {
    STATE_ANGER = 1,
    STATE_APPROACH = 2,
    STATE_BOOT = 3,
    STATE_DAMAGE = 4,
    STATE_DESTRUCTION = 5,
    STATE_DORMANT = 6,
    STATE_IDLE = 7,   /* no such state is left in the game */
    STATE_PUNISHMENT = 8,
    STATE_RUSH = 9,
    STATE_STRATEGY = 10,
    STATE_SUCTION = 11,
    STATE_TRAMPLE = 12
};

enum Event {
    EVENT_ANGER = 1,
    EVENT_APPROACH = 2,
    EVENT_BOOT = 3,
    EVENT_DAMAGE = 4,
    EVENT_DESTRUCTION = 5,
    EVENT_DORMANT = 6,
    EVENT_IDLE = 7,
    EVENT_RUSH = 8,
    EVENT_STRATEGY = 9,
    EVENT_SWITCH_STRATEGY = 10,
    EVENT_TRAMPLE = 11
};

struct Process;
struct State;
struct Machine;
struct Tracer;

/* What a transition can leave behind: a method of the process that runs when the new state has been entered. */
typedef void (Process::*After)(Machine *machine);

/*
 * The enemy itself (original name "Elephant"): the data are in the class below this one, the functions that do nothing are here.
 * The states call them: one for each state and pass, one when a state begins, and some when an event arrives.
 */
struct Process {
    virtual s32 interactAnger(Machine *machine) { return 0; }               /* 0x00 */
    virtual s32 interactApproach(Machine *machine) { return 0; }            /* 0x04 */
    virtual s32 interactBoot(Machine *machine) { return 0; }                /* 0x08 */
    virtual s32 interactDamage(Machine *machine) { return 0; }              /* 0x0C */
    virtual s32 interactDestruction(Machine *machine) { return 0; }         /* 0x10 */
    virtual s32 interactDormant(Machine *machine) { return 0; }             /* 0x14 */
    virtual s32 interactIdle(Machine *machine) { return 0; }                /* 0x18 */
    virtual s32 interactPunishment(Machine *machine) { return 0; }          /* 0x1C */
    virtual s32 interactRush(Machine *machine) { return 0; }                /* 0x20 */
    virtual s32 interactStrategy(Machine *machine) { return 0; }            /* 0x24 */
    virtual s32 interactSuction(Machine *machine) { return 0; }             /* 0x28 */
    virtual s32 interactTrample(Machine *machine) { return 0; }             /* 0x2C */
    virtual s32 updateAnger(Machine *machine) { return 0; }                 /* 0x30 */
    virtual s32 updateApproach(Machine *machine) { return 0; }              /* 0x34 */
    virtual s32 updateBoot(Machine *machine) { return 0; }                  /* 0x38 */
    virtual s32 updateDamage(Machine *machine) { return 0; }                /* 0x3C */
    virtual s32 updateDestruction(Machine *machine) { return 0; }           /* 0x40 */
    virtual s32 updateDormant(Machine *machine) { return 0; }               /* 0x44 */
    virtual s32 updateIdle(Machine *machine) { return 0; }                  /* 0x48 */
    virtual s32 updatePunishment(Machine *machine) { return 0; }            /* 0x4C */
    virtual s32 updateRush(Machine *machine) { return 0; }                  /* 0x50 */
    virtual s32 updateStrategy(Machine *machine) { return 0; }              /* 0x54 */
    virtual s32 updateSuction(Machine *machine) { return 0; }               /* 0x58 */
    virtual s32 updateTrample(Machine *machine) { return 0; }               /* 0x5C */
    virtual s32 preDrawAnger(Machine *machine) { return 0; }                /* 0x60 */
    virtual s32 preDrawApproach(Machine *machine) { return 0; }             /* 0x64 */
    virtual s32 preDrawBoot(Machine *machine) { return 0; }                 /* 0x68 */
    virtual s32 preDrawDamage(Machine *machine) { return 0; }               /* 0x6C */
    virtual s32 preDrawDestruction(Machine *machine) { return 0; }          /* 0x70 */
    virtual s32 preDrawDormant(Machine *machine) { return 0; }              /* 0x74 */
    virtual s32 preDrawIdle(Machine *machine) { return 0; }                 /* 0x78 */
    virtual s32 preDrawPunishment(Machine *machine) { return 0; }           /* 0x7C */
    virtual s32 preDrawRush(Machine *machine) { return 0; }                 /* 0x80 */
    virtual s32 preDrawStrategy(Machine *machine) { return 0; }             /* 0x84 */
    virtual s32 preDrawSuction(Machine *machine) { return 0; }              /* 0x88 */
    virtual s32 preDrawTrample(Machine *machine) { return 0; }              /* 0x8C */
    virtual const char *getName() { return ""; }                            /* 0x90 */
    virtual void onUnhandled(s32 state, s32 event) {}                       /* 0x94 */
    virtual s32 enterAnger(Machine *machine) { return 0; }                  /* 0x98 */
    virtual s32 enterApproach(Machine *machine) { return 0; }               /* 0x9C */
    virtual s32 enterBoot(Machine *machine) { return 0; }                   /* 0xA0 */
    virtual s32 enterDamage(Machine *machine) { return 0; }                 /* 0xA4 */
    virtual s32 enterDestruction(Machine *machine) { return 0; }            /* 0xA8 */
    virtual s32 enterDormant(Machine *machine) { return 0; }                /* 0xAC */
    virtual s32 enterIdle(Machine *machine) { return 0; }                   /* 0xB0 */
    virtual s32 start(Machine *machine) { return 0; }                       /* 0xB4 */
    virtual s32 interact(Machine *machine) { return 0; }                    /* 0xB8 */
    virtual s32 enterPunishment(Machine *machine) { return 0; }             /* 0xBC */
    virtual s32 enterRush(Machine *machine) { return 0; }                   /* 0xC0 */
    virtual s32 update(Machine *machine) { return 0; }                      /* 0xC4 */
    virtual s32 enterSuction(Machine *machine) { return 0; }                /* 0xC8 */
    virtual s32 onSwitchStrategy() { return 0; }                            /* 0xCC */
    virtual s32 enterTrample(Machine *machine) { return 0; }                /* 0xD0 */
    virtual s32 preDraw(Machine *machine) { return 0; }                     /* 0xD4 */
    virtual ~Process() throw() {}                /* 0xD8, 0xDC */
};

/* Is told about every event and every change of the state, and could forbid them. This one does nothing. */
struct Tracer {
    virtual bool mayEnter(Machine *machine, s32 from, s32 to) { return true; }
    virtual void entered(Machine *machine, s32 from, s32 to, bool done) {}
    virtual bool mayDispatch(Machine *machine, s32 state, s32 event) { return true; }
    virtual void dispatched(Machine *machine, s32 state, s32 event, bool allowed, bool handled) {}
};

/* Writes the names of the events and states into the log. */
struct LogTracer : Tracer {
    s32 *depth;     /* how many events are being handled at the moment */

    virtual void entered(Machine *machine, s32 from, s32 to, bool done);
    virtual bool mayDispatch(Machine *machine, s32 state, s32 event);
    virtual void dispatched(Machine *machine, s32 state, s32 event, bool allowed, bool handled);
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

    static State *initialState();                /* Dormant */
    void setTracer(Tracer *tracer);              /* 0: none */
    /* Enters a state. A state that only chooses is asked for the next one until one can stay. 0: stay in the present one. */
    bool enter(State *next);
    /* Hands an event to the present state; false if it does not know it. */
    bool dispatch(s32 event);
    Process *getProcess() { return process; }

    /* One for each event; dispatch finds them in a table. */
    bool none(After *after) { return false; }
    bool anger(After *after);
    bool approach(After *after);
    bool boot(After *after);
    bool damage(After *after);
    bool destruction(After *after);
    bool dormant(After *after);
    bool idle(After *after);
    bool rush(After *after);
    bool strategy(After *after);
    bool switchStrategy(After *after);
    bool trample(After *after);
};

/* The state of an enemy: an object without data. Each function of a pass and of an event is handed the machine and its process. */
struct State {
    virtual void enter(Machine *machine, Process *process) = 0;
    virtual void exit(Machine *machine, Process *process) {}
    virtual s32 getId() = 0;
    /* A state in which nothing can stay: choose says at once which one follows. */
    virtual bool isChoice() { return false; }
    virtual State *choose(Machine *machine, Process *process) { return 0; }
    virtual s32 interact(Machine *machine, Process *process) = 0;
    virtual s32 update(Machine *machine, Process *process) = 0;
    virtual s32 preDraw(Machine *machine, Process *process) = 0;

    /* The events. What a state does not know is reported to the process and changes nothing. */
    virtual State *anger(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_ANGER); }
    virtual State *approach(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_APPROACH); }
    virtual State *boot(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_BOOT); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_DAMAGE); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_DESTRUCTION); }
    virtual State *dormant(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_DORMANT); }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_IDLE); }
    virtual State *rush(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_RUSH); }
    virtual State *strategy(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_STRATEGY); }
    virtual State *switchStrategy(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_SWITCH_STRATEGY); }
    virtual State *trample(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_TRAMPLE); }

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

struct Anger;
struct Approach;
struct Boot;
struct Damage;
struct Destruction;
struct Dormant;
struct Punishment;
struct Rush;
struct Strategy;
struct Suction;
struct Trample;

struct Anger : State {
    virtual void enter(Machine *machine, Process *process) { process->enterAnger(machine); }
    virtual s32 getId() { return STATE_ANGER; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactAnger(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateAnger(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawAnger(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *strategy(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Strategy>(machine, process); }
};

struct Approach : State {
    virtual void enter(Machine *machine, Process *process) { process->enterApproach(machine); }
    virtual s32 getId() { return STATE_APPROACH; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactApproach(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateApproach(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawApproach(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
    virtual State *strategy(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Strategy>(machine, process); }
};

struct Boot : State {
    virtual void enter(Machine *machine, Process *process) { process->enterBoot(machine); }
    virtual s32 getId() { return STATE_BOOT; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactBoot(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateBoot(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawBoot(machine); }
    virtual State *strategy(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Strategy>(machine, process); }
};

struct Damage : State {
    virtual void enter(Machine *machine, Process *process) { process->enterDamage(machine); }
    virtual s32 getId() { return STATE_DAMAGE; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactDamage(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateDamage(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawDamage(machine); }
    virtual State *anger(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Anger>(machine, process); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
    virtual State *rush(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Rush>(machine, process); }
    virtual State *trample(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Trample>(machine, process); }
};

struct Destruction : State {
    virtual void enter(Machine *machine, Process *process) { process->enterDestruction(machine); }
    virtual s32 getId() { return STATE_DESTRUCTION; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactDestruction(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateDestruction(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawDestruction(machine); }
};

struct Dormant : State {
    virtual void enter(Machine *machine, Process *process) { process->enterDormant(machine); }
    virtual s32 getId() { return STATE_DORMANT; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactDormant(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateDormant(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawDormant(machine); }
    virtual State *boot(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Boot>(machine, process); }
    virtual State *dormant(Machine *machine, Process *process, bool *handled, After *after) { exit(machine, process); return Machine::initialState(); }
};

struct Punishment : State {
    virtual void enter(Machine *machine, Process *process) { process->enterPunishment(machine); }
    virtual s32 getId() { return STATE_PUNISHMENT; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactPunishment(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updatePunishment(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawPunishment(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
    virtual State *strategy(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Strategy>(machine, process); }
};

struct Rush : State {
    virtual void enter(Machine *machine, Process *process) { process->enterRush(machine); }
    virtual s32 getId() { return STATE_RUSH; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactRush(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateRush(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawRush(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
    virtual State *strategy(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Strategy>(machine, process); }
};

struct Strategy : State {
    virtual void enter(Machine *machine, Process *process) {}
    virtual s32 getId() { return STATE_STRATEGY; }
    virtual bool isChoice() { return true; }
    virtual State *choose(Machine *machine, Process *process)
    {
        bool handled;
        After after = 0;
        return switchStrategy(machine, process, &handled, &after);
    }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactStrategy(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateStrategy(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawStrategy(machine); }
    virtual State *switchStrategy(Machine *machine, Process *process, bool *handled, After *after)
    {
        switch (process->onSwitchStrategy()) {
        case 0:
            return leaveFor<Approach>(machine, process);
        case 1:
            return leaveFor<Trample>(machine, process);
        case 2:
            return leaveFor<Suction>(machine, process);
        case 3:
            return leaveFor<Punishment>(machine, process);
        case 4:
            return leaveFor<Rush>(machine, process);
        default:
            return 0;
        }
    }
};

struct Suction : State {
    virtual void enter(Machine *machine, Process *process) { process->enterSuction(machine); }
    virtual s32 getId() { return STATE_SUCTION; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactSuction(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateSuction(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawSuction(machine); }
    virtual State *anger(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Anger>(machine, process); }
    virtual State *approach(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Approach>(machine, process); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
    virtual State *strategy(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Strategy>(machine, process); }
};

struct Trample : State {
    virtual void enter(Machine *machine, Process *process) { process->enterTrample(machine); }
    virtual s32 getId() { return STATE_TRAMPLE; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactTrample(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateTrample(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawTrample(machine); }
    virtual State *anger(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Anger>(machine, process); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
    virtual State *strategy(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Strategy>(machine, process); }
};

} // namespace zak_zou
} // namespace enemy

#endif
