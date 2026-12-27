#ifndef GAME_ENEMIES_KIZ_CAM_STATES_H
#define GAME_ENEMIES_KIZ_CAM_STATES_H

#include "game/enemies/state_machine.h"

/*
 * The states of the flying camera zak_kiz_cam and of its form with a lamp, zak_kiz_lgt.
 *
 * What each class here is for: state_machine.h. The names of the states and events are the original ones, from the tables of the tracer.
 */
namespace enemy {
namespace zak_kiz {

enum StateId {
    STATE_DAMAGE = 1,
    STATE_DESTRUCTION = 2,
    STATE_ENCOUNTER = 3,
    STATE_FOLLOW = 4,
    STATE_GENERATION = 5,
    STATE_IDLE = 6
};

enum Event {
    EVENT_DAMAGE = 1,
    EVENT_DESTRUCTION = 2,
    EVENT_ENCOUNTER = 3,
    EVENT_FOLLOW = 4,
    EVENT_GENERATION = 5,
    EVENT_IDLE = 6
};

struct Process;
struct State;
struct Machine;
struct Tracer;

/* What a transition can leave behind: a method of the process that runs when the new state has been entered. */
typedef void (Process::*After)(Machine *machine);

/*
 * The enemy itself (original name "Camera"): the data are in the class below this one, the functions that do nothing are here.
 * The states call them: one for each state and pass, one when a state begins, and some when an event arrives.
 */
struct Process {
    virtual s32 interactDamage(Machine *machine) { return 0; }              /* 0x00 */
    virtual s32 interactDestruction(Machine *machine) { return 0; }         /* 0x04 */
    virtual s32 interactEncounter(Machine *machine) { return 0; }           /* 0x08 */
    virtual s32 interactFollow(Machine *machine) { return 0; }              /* 0x0C */
    virtual s32 interactGeneration(Machine *machine) { return 0; }          /* 0x10 */
    virtual s32 interactIdle(Machine *machine) { return 0; }                /* 0x14 */
    virtual s32 updateDamage(Machine *machine) { return 0; }                /* 0x18 */
    virtual s32 updateDestruction(Machine *machine) { return 0; }           /* 0x1C */
    virtual s32 updateEncounter(Machine *machine) { return 0; }             /* 0x20 */
    virtual s32 updateFollow(Machine *machine) { return 0; }                /* 0x24 */
    virtual s32 updateGeneration(Machine *machine) { return 0; }            /* 0x28 */
    virtual s32 updateIdle(Machine *machine) { return 0; }                  /* 0x2C */
    virtual s32 preDrawDamage(Machine *machine) { return 0; }               /* 0x30 */
    virtual s32 preDrawDestruction(Machine *machine) { return 0; }          /* 0x34 */
    virtual s32 preDrawEncounter(Machine *machine) { return 0; }            /* 0x38 */
    virtual s32 preDrawFollow(Machine *machine) { return 0; }               /* 0x3C */
    virtual s32 preDrawGeneration(Machine *machine) { return 0; }           /* 0x40 */
    virtual s32 preDrawIdle(Machine *machine) { return 0; }                 /* 0x44 */
    virtual const char *getName() { return ""; }                            /* 0x48 */
    virtual void onUnhandled(s32 state, s32 event) {}                       /* 0x4C */
    virtual s32 enterDamage(Machine *machine) { return 0; }                 /* 0x50 */
    virtual s32 enterDestruction(Machine *machine) { return 0; }            /* 0x54 */
    virtual s32 enterEncounter(Machine *machine) { return 0; }              /* 0x58 */
    virtual s32 enterFollow(Machine *machine) { return 0; }                 /* 0x5C */
    virtual s32 enterGeneration(Machine *machine) { return 0; }             /* 0x60 */
    virtual s32 enterIdle(Machine *machine) { return 0; }                   /* 0x64 */
    virtual s32 start(Machine *machine) { return 0; }                       /* 0x68 */
    virtual s32 interact(Machine *machine) { return 0; }                    /* 0x6C */
    virtual s32 update(Machine *machine) { return 0; }                      /* 0x70 */
    virtual s32 preDraw(Machine *machine) { return 0; }                     /* 0x74 */
    virtual ~Process() throw() {}                /* 0x78, 0x7C */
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

    static State *initialState();                /* Idle */
    void setTracer(Tracer *tracer);              /* 0: none */
    /* Enters a state. A state that only chooses is asked for the next one until one can stay. 0: stay in the present one. */
    bool enter(State *next);
    /* Hands an event to the present state; false if it does not know it. */
    bool dispatch(s32 event);
    Process *getProcess() { return process; }

    /* One for each event; dispatch finds them in a table. */
    bool none(After *after) { return false; }
    bool damage(After *after);
    bool destruction(After *after);
    bool encounter(After *after);
    bool follow(After *after);
    bool generation(After *after);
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
    virtual s32 interact(Machine *machine, Process *process) = 0;
    virtual s32 update(Machine *machine, Process *process) = 0;
    virtual s32 preDraw(Machine *machine, Process *process) = 0;

    /* The events. What a state does not know is reported to the process and changes nothing. */
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_DAMAGE); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_DESTRUCTION); }
    virtual State *encounter(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_ENCOUNTER); }
    virtual State *follow(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_FOLLOW); }
    virtual State *generation(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_GENERATION); }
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

struct Damage;
struct Destruction;
struct Encounter;
struct Follow;
struct Generation;
struct Idle;

struct Damage : State {
    virtual void enter(Machine *machine, Process *process) { process->enterDamage(machine); }
    virtual s32 getId() { return STATE_DAMAGE; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactDamage(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateDamage(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawDamage(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
    virtual State *encounter(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Encounter>(machine, process); }
};

struct Destruction : State {
    virtual void enter(Machine *machine, Process *process) { process->enterDestruction(machine); }
    virtual s32 getId() { return STATE_DESTRUCTION; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactDestruction(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateDestruction(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawDestruction(machine); }
};

struct Encounter : State {
    virtual void enter(Machine *machine, Process *process) { process->enterEncounter(machine); }
    virtual s32 getId() { return STATE_ENCOUNTER; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactEncounter(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateEncounter(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawEncounter(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
    virtual State *follow(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Follow>(machine, process); }
};

struct Follow : State {
    virtual void enter(Machine *machine, Process *process) { process->enterFollow(machine); }
    virtual s32 getId() { return STATE_FOLLOW; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactFollow(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateFollow(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawFollow(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
    virtual State *encounter(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Encounter>(machine, process); }
    virtual State *generation(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Generation>(machine, process); }
};

struct Generation : State {
    virtual void enter(Machine *machine, Process *process) { process->enterGeneration(machine); }
    virtual s32 getId() { return STATE_GENERATION; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactGeneration(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateGeneration(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawGeneration(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
    virtual State *follow(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Follow>(machine, process); }
};

struct Idle : State {
    virtual void enter(Machine *machine, Process *process) { process->enterIdle(machine); }
    virtual s32 getId() { return STATE_IDLE; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactIdle(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateIdle(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawIdle(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
    virtual State *encounter(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Encounter>(machine, process); }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { exit(machine, process); return Machine::initialState(); }
};

} // namespace zak_kiz
} // namespace enemy

#endif
