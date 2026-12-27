#ifndef GAME_ENEMIES_RIDER_STATES_H
#define GAME_ENEMIES_RIDER_STATES_H

#include "game/enemies/state_machine.h"

/*
 * The states of a monkey that rides on an enemy. Only Idle is used: nobody sends the other event, and its state does nothing but
 * count a time of 0.1 seconds again and again.
 *
 * What each class here is for: state_machine.h. The names of the states and events are ours.
 */
namespace enemy {
namespace monkey_rider {

enum StateId {
    STATE_UNUSED = 1,
    STATE_IDLE = 2
};

enum Event {
    EVENT_UNUSED = 1,
    EVENT_IDLE = 2
};

struct Process;
struct State;
struct Machine;
struct Tracer;

/* What a transition can leave behind: a method of the process that runs when the new state has been entered. */
typedef void (Process::*After)(Machine *machine);

/*
 * The enemy itself (original name "Monkey"): the data are in the class below this one, the functions that do nothing are here.
 * The states call them: one for each state and pass, one when a state begins, and some when an event arrives.
 */
struct Process {
    virtual s32 drawUnused(Machine *machine) { return 0; }                  /* 0x00 */
    virtual s32 drawIdle(Machine *machine) { return 0; }                    /* 0x04 */
    virtual s32 interactUnused(Machine *machine) { return 0; }              /* 0x08 */
    virtual s32 interactIdle(Machine *machine) { return 0; }                /* 0x0C */
    virtual s32 updateUnused(Machine *machine) { return 0; }                /* 0x10 */
    virtual s32 updateIdle(Machine *machine) { return 0; }                  /* 0x14 */
    virtual s32 preDrawUnused(Machine *machine) { return 0; }               /* 0x18 */
    virtual s32 preDrawIdle(Machine *machine) { return 0; }                 /* 0x1C */
    virtual const char *getName() { return ""; }                            /* 0x20 */
    virtual void onUnhandled(s32 state, s32 event) {}                       /* 0x24 */
    virtual s32 enterUnused(Machine *machine) { return 0; }                 /* 0x28 */
    virtual s32 draw(Machine *machine) { return 0; }                        /* 0x2C */
    virtual s32 enterIdle(Machine *machine) { return 0; }                   /* 0x30 */
    virtual s32 start(Machine *machine) { return 0; }                       /* 0x34 */
    virtual s32 interact(Machine *machine) { return 0; }                    /* 0x38 */
    virtual s32 update(Machine *machine) { return 0; }                      /* 0x3C */
    virtual s32 preDraw(Machine *machine) { return 0; }                     /* 0x40 */
    virtual ~Process() throw() {}                /* 0x44, 0x48 */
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

    static State *initialState();                /* Idle */
    void setTracer(Tracer *tracer);              /* 0: none */
    /* Enters a state. A state that only chooses is asked for the next one until one can stay. 0: stay in the present one. */
    bool enter(State *next);
    /* Hands an event to the present state; false if it does not know it. */
    bool dispatch(s32 event);
    Process *getProcess() { return process; }

    /* One for each event; dispatch finds them in a table. */
    bool none(After *after) { return false; }
    bool unused(After *after);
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
    virtual State *unused(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_UNUSED); }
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

struct Unused;
struct Idle;

struct Unused : State {
    virtual void enter(Machine *machine, Process *process) { process->enterUnused(machine); }
    virtual s32 getId() { return STATE_UNUSED; }
    virtual s32 draw(Machine *machine, Process *process) { return process->drawUnused(machine); }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactUnused(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateUnused(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawUnused(machine); }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { exit(machine, process); return Machine::initialState(); }
};

struct Idle : State {
    virtual void enter(Machine *machine, Process *process) { process->enterIdle(machine); }
    virtual s32 getId() { return STATE_IDLE; }
    virtual s32 draw(Machine *machine, Process *process) { return process->drawIdle(machine); }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactIdle(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateIdle(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawIdle(machine); }
    virtual State *unused(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Unused>(machine, process); }
};

} // namespace monkey_rider
} // namespace enemy

#endif
