#ifndef GAME_ENEMIES_GUNPOD_STATES_H
#define GAME_ENEMIES_GUNPOD_STATES_H

#include "game/enemies/state_machine.h"

/*
 * The states of the gun on the back of an elephant (zak_zou). The elephant sends the events.
 *
 * What each class here is for: state_machine.h. The names of the states and events are ours.
 */
namespace enemy {
namespace gunpod {

enum StateId {
    STATE_ATTACK = 1,
    STATE_DESTRUCTION = 2,
    STATE_DORMANT = 3,
    STATE_IDLE = 4
};

enum Event {
    EVENT_ATTACK = 1,
    EVENT_DESTRUCTION = 2,
    EVENT_DORMANT = 3,
    EVENT_IDLE = 4
};

struct Process;
struct State;
struct Machine;
struct Tracer;

/* What a transition can leave behind: a method of the process that runs when the new state has been entered. */
typedef void (Process::*After)(Machine *machine);

/*
 * The enemy itself (original name "Gunpod"): the data are in the class below this one, the functions that do nothing are here.
 * The states call them: one for each state and pass, one when a state begins, and some when an event arrives.
 */
struct Process {
    virtual s32 drawAttack(Machine *machine) { return 0; }                  /* 0x00 */
    virtual s32 drawDestruction(Machine *machine) { return 0; }             /* 0x04 */
    virtual s32 drawDormant(Machine *machine) { return 0; }                 /* 0x08 */
    virtual s32 drawIdle(Machine *machine) { return 0; }                    /* 0x0C */
    virtual s32 interactAttack(Machine *machine) { return 0; }              /* 0x10 */
    virtual s32 interactDestruction(Machine *machine) { return 0; }         /* 0x14 */
    virtual s32 interactDormant(Machine *machine) { return 0; }             /* 0x18 */
    virtual s32 interactIdle(Machine *machine) { return 0; }                /* 0x1C */
    virtual s32 updateAttack(Machine *machine) { return 0; }                /* 0x20 */
    virtual s32 updateDestruction(Machine *machine) { return 0; }           /* 0x24 */
    virtual s32 updateDormant(Machine *machine) { return 0; }               /* 0x28 */
    virtual s32 updateIdle(Machine *machine) { return 0; }                  /* 0x2C */
    virtual s32 preDrawAttack(Machine *machine) { return 0; }               /* 0x30 */
    virtual s32 preDrawDestruction(Machine *machine) { return 0; }          /* 0x34 */
    virtual s32 preDrawDormant(Machine *machine) { return 0; }              /* 0x38 */
    virtual s32 preDrawIdle(Machine *machine) { return 0; }                 /* 0x3C */
    virtual const char *getName() { return ""; }                            /* 0x40 */
    virtual void onUnhandled(s32 state, s32 event) {}                       /* 0x44 */
    virtual s32 enterAttack(Machine *machine) { return 0; }                 /* 0x48 */
    virtual s32 enterDestruction(Machine *machine) { return 0; }            /* 0x4C */
    virtual s32 enterDormant(Machine *machine) { return 0; }                /* 0x50 */
    virtual s32 draw(Machine *machine) { return 0; }                        /* 0x54 */
    virtual s32 enterIdle(Machine *machine) { return 0; }                   /* 0x58 */
    virtual s32 start(Machine *machine) { return 0; }                       /* 0x5C */
    virtual s32 interact(Machine *machine) { return 0; }                    /* 0x60 */
    virtual s32 update(Machine *machine) { return 0; }                      /* 0x64 */
    virtual s32 preDraw(Machine *machine) { return 0; }                     /* 0x68 */
    virtual ~Process() throw() {}                /* 0x6C, 0x70 */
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

    static State *initialState();                /* Dormant */
    void setTracer(Tracer *tracer);              /* 0: none */
    /* Enters a state. A state that only chooses is asked for the next one until one can stay. 0: stay in the present one. */
    bool enter(State *next);
    /* Hands an event to the present state; false if it does not know it. */
    bool dispatch(s32 event);
    Process *getProcess() { return process; }

    /* One for each event; dispatch finds them in a table. */
    bool none(After *after) { return false; }
    bool attack(After *after);
    bool destruction(After *after);
    bool dormant(After *after);
    bool idle(After *after);
};

/* The state of an enemy: an object without data. Each function of a pass and of an event is handed the machine and its process. */
struct State {
    virtual void enter(Machine *machine, Process *process) = 0;
    virtual void exit(Machine *machine, Process *process) {}
    virtual s32 getId() = 0;
    /* A state in which nothing can stay: choose says at once which one follows. */
    virtual bool isChoice() { return false; }
    virtual State *choose(Machine *machine, Process *process) { return 0; }
    virtual s32 draw(Machine *machine, Process *process) = 0;
    virtual s32 interact(Machine *machine, Process *process) = 0;
    virtual s32 update(Machine *machine, Process *process) = 0;
    virtual s32 preDraw(Machine *machine, Process *process) = 0;

    /* The events. What a state does not know is reported to the process and changes nothing. */
    virtual State *attack(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_ATTACK); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_DESTRUCTION); }
    virtual State *dormant(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_DORMANT); }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_IDLE); }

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

struct Attack;
struct Destruction;
struct Dormant;
struct Idle;

struct Attack : State {
    virtual void enter(Machine *machine, Process *process) { process->enterAttack(machine); }
    virtual s32 getId() { return STATE_ATTACK; }
    virtual s32 draw(Machine *machine, Process *process) { return process->drawAttack(machine); }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactAttack(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateAttack(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawAttack(machine); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Idle>(machine, process); }
};

struct Destruction : State {
    virtual void enter(Machine *machine, Process *process) { process->enterDestruction(machine); }
    virtual s32 getId() { return STATE_DESTRUCTION; }
    virtual s32 draw(Machine *machine, Process *process) { return process->drawDestruction(machine); }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactDestruction(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateDestruction(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawDestruction(machine); }
};

struct Dormant : State {
    virtual void enter(Machine *machine, Process *process) { process->enterDormant(machine); }
    virtual s32 getId() { return STATE_DORMANT; }
    virtual s32 draw(Machine *machine, Process *process) { return process->drawDormant(machine); }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactDormant(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateDormant(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawDormant(machine); }
    virtual State *attack(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Attack>(machine, process); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
    virtual State *dormant(Machine *machine, Process *process, bool *handled, After *after) { exit(machine, process); return Machine::initialState(); }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Idle>(machine, process); }
};

struct Idle : State {
    virtual void enter(Machine *machine, Process *process) { process->enterIdle(machine); }
    virtual s32 getId() { return STATE_IDLE; }
    virtual s32 draw(Machine *machine, Process *process) { return process->drawIdle(machine); }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactIdle(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateIdle(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawIdle(machine); }
    virtual State *attack(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Attack>(machine, process); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
};

} // namespace gunpod
} // namespace enemy

#endif
