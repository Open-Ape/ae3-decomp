#ifndef GAME_ENEMIES_POW_STATES_H
#define GAME_ENEMIES_POW_STATES_H

#include "game/enemies/state_machine.h"

/*
 * The states of the power loader zak_pow_nrm, a walking machine that a monkey drives.
 *
 * What each class here is for: state_machine.h. The names of the states and events are the original ones, from the tables of the tracer.
 */
namespace enemy {
namespace zak_pow {

enum StateId {
    STATE_APPEARANCE = 1,
    STATE_APPROACH = 2,
    STATE_DAMAGE = 3,
    STATE_DESTRUCTION = 4,
    STATE_DORMANT = 5,
    STATE_ENCOUNTER = 6,
    STATE_ENCOUNTERED_SEQUENCE = 7,
    STATE_ESCAPE = 8,
    STATE_IDLE = 9,
    STATE_IMPULSE = 10,
    STATE_TEST = 11,
    STATE_TRANSFORMATION = 12
};

enum Event {
    EVENT_APPEARANCE = 1,
    EVENT_DAMAGE = 2,
    EVENT_DESTRUCTION = 3,
    EVENT_DORMANT = 4,
    EVENT_ENCOUNTER = 5,
    EVENT_ENCOUNTERED_SEQUENCE = 6,
    EVENT_IDLE = 7,
    EVENT_IMPULSE = 8,
    EVENT_LOOK = 9,
    EVENT_STEP_SEQUENCE = 10,
    EVENT_TRANSFORMATION = 11
};

struct Process;
struct State;
struct Machine;
struct Tracer;

/* What a transition can leave behind: a method of the process that runs when the new state has been entered. */
typedef void (Process::*After)(Machine *machine);

/*
 * The enemy itself (original name "PowerLoader"): the data are in the class below this one, the functions that do nothing are here.
 * The states call them: one for each state and pass, one when a state begins, and some when an event arrives.
 */
struct Process {
    virtual s32 interactAppearance(Machine *machine) { return 0; }          /* 0x00 */
    virtual s32 interactApproach(Machine *machine) { return 0; }            /* 0x04 */
    virtual s32 interactDamage(Machine *machine) { return 0; }              /* 0x08 */
    virtual s32 interactDestruction(Machine *machine) { return 0; }         /* 0x0C */
    virtual s32 interactDormant(Machine *machine) { return 0; }             /* 0x10 */
    virtual s32 interactEncounter(Machine *machine) { return 0; }           /* 0x14 */
    virtual s32 interactEncounteredSequence(Machine *machine) { return 0; } /* 0x18 */
    virtual s32 interactEscape(Machine *machine) { return 0; }              /* 0x1C */
    virtual s32 interactIdle(Machine *machine) { return 0; }                /* 0x20 */
    virtual s32 interactImpulse(Machine *machine) { return 0; }             /* 0x24 */
    virtual s32 interactTest(Machine *machine) { return 0; }                /* 0x28 */
    virtual s32 interactTransformation(Machine *machine) { return 0; }      /* 0x2C */
    virtual s32 updateAppearance(Machine *machine) { return 0; }            /* 0x30 */
    virtual s32 updateApproach(Machine *machine) { return 0; }              /* 0x34 */
    virtual s32 updateDamage(Machine *machine) { return 0; }                /* 0x38 */
    virtual s32 updateDestruction(Machine *machine) { return 0; }           /* 0x3C */
    virtual s32 updateDormant(Machine *machine) { return 0; }               /* 0x40 */
    virtual s32 updateEncounter(Machine *machine) { return 0; }             /* 0x44 */
    virtual s32 updateEncounteredSequence(Machine *machine) { return 0; }   /* 0x48 */
    virtual s32 updateEscape(Machine *machine) { return 0; }                /* 0x4C */
    virtual s32 updateIdle(Machine *machine) { return 0; }                  /* 0x50 */
    virtual s32 updateImpulse(Machine *machine) { return 0; }               /* 0x54 */
    virtual s32 updateTest(Machine *machine) { return 0; }                  /* 0x58 */
    virtual s32 updateTransformation(Machine *machine) { return 0; }        /* 0x5C */
    virtual s32 preDrawAppearance(Machine *machine) { return 0; }           /* 0x60 */
    virtual s32 preDrawApproach(Machine *machine) { return 0; }             /* 0x64 */
    virtual s32 preDrawDamage(Machine *machine) { return 0; }               /* 0x68 */
    virtual s32 preDrawDestruction(Machine *machine) { return 0; }          /* 0x6C */
    virtual s32 preDrawDormant(Machine *machine) { return 0; }              /* 0x70 */
    virtual s32 preDrawEncounter(Machine *machine) { return 0; }            /* 0x74 */
    virtual s32 preDrawEncounteredSequence(Machine *machine) { return 0; }  /* 0x78 */
    virtual s32 preDrawEscape(Machine *machine) { return 0; }               /* 0x7C */
    virtual s32 preDrawIdle(Machine *machine) { return 0; }                 /* 0x80 */
    virtual s32 preDrawImpulse(Machine *machine) { return 0; }              /* 0x84 */
    virtual s32 preDrawTest(Machine *machine) { return 0; }                 /* 0x88 */
    virtual s32 preDrawTransformation(Machine *machine) { return 0; }       /* 0x8C */
    virtual const char *getName() { return ""; }                            /* 0x90 */
    virtual void onUnhandled(s32 state, s32 event) {}                       /* 0x94 */
    virtual s32 enterAppearance(Machine *machine) { return 0; }             /* 0x98 */
    virtual s32 enterApproach(Machine *machine) { return 0; }               /* 0x9C */
    virtual s32 enterDamage(Machine *machine) { return 0; }                 /* 0xA0 */
    virtual s32 enterDestruction(Machine *machine) { return 0; }            /* 0xA4 */
    virtual s32 enterDormant(Machine *machine) { return 0; }                /* 0xA8 */
    virtual s32 enterEncounter(Machine *machine) { return 0; }              /* 0xAC */
    virtual s32 enterEscape(Machine *machine) { return 0; }                 /* 0xB0 */
    virtual s32 enterIdle(Machine *machine) { return 0; }                   /* 0xB4 */
    virtual s32 enterImpulse(Machine *machine) { return 0; }                /* 0xB8 */
    virtual s32 start(Machine *machine) { return 0; }                       /* 0xBC */
    virtual s32 interact(Machine *machine) { return 0; }                    /* 0xC0 */
    virtual s32 onLook(Machine *machine) { return 0; }                      /* 0xC4 */
    virtual s32 onEncounteredSequence(Machine *machine) { return 0; }       /* 0xC8 */
    virtual s32 update(Machine *machine) { return 0; }                      /* 0xCC */
    virtual s32 onStepSequence() { return 0; }                              /* 0xD0 */
    virtual s32 enterTest(Machine *machine) { return 0; }                   /* 0xD4 */
    virtual s32 enterTransformation(Machine *machine) { return 0; }         /* 0xD8 */
    virtual s32 preDraw(Machine *machine) { return 0; }                     /* 0xDC */
    virtual ~Process() throw() {}                /* 0xE0, 0xE4 */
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
    bool appearance(After *after);
    bool damage(After *after);
    bool destruction(After *after);
    bool dormant(After *after);
    bool encounter(After *after);
    bool encounteredSequence(After *after);
    bool idle(After *after);
    bool impulse(After *after);
    bool look(After *after);
    bool stepSequence(After *after);
    bool transformation(After *after);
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
    virtual State *appearance(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_APPEARANCE); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_DAMAGE); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_DESTRUCTION); }
    virtual State *dormant(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_DORMANT); }
    virtual State *encounter(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_ENCOUNTER); }
    virtual State *encounteredSequence(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_ENCOUNTERED_SEQUENCE); }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_IDLE); }
    virtual State *impulse(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_IMPULSE); }
    virtual State *look(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_LOOK); }
    virtual State *stepSequence(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_STEP_SEQUENCE); }
    virtual State *transformation(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_TRANSFORMATION); }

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

struct Appearance;
struct Approach;
struct Damage;
struct Destruction;
struct Dormant;
struct Encounter;
struct EncounteredSequence;
struct Escape;
struct Idle;
struct Impulse;
struct Test;
struct Transformation;

struct Appearance : State {
    virtual void enter(Machine *machine, Process *process) { process->enterAppearance(machine); }
    virtual s32 getId() { return STATE_APPEARANCE; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactAppearance(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateAppearance(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawAppearance(machine); }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Idle>(machine, process); }
};

struct Approach : State {
    virtual void enter(Machine *machine, Process *process) { process->enterApproach(machine); }
    virtual s32 getId() { return STATE_APPROACH; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactApproach(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateApproach(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawApproach(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Idle>(machine, process); }
    virtual State *stepSequence(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<EncounteredSequence>(machine, process); }
};

struct Damage : State {
    virtual void enter(Machine *machine, Process *process) { process->enterDamage(machine); }
    virtual s32 getId() { return STATE_DAMAGE; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactDamage(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateDamage(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawDamage(machine); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
    virtual State *dormant(Machine *machine, Process *process, bool *handled, After *after) { exit(machine, process); return Machine::initialState(); }
    virtual State *encounter(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Encounter>(machine, process); }
    virtual State *impulse(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Impulse>(machine, process); }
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
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
    virtual State *dormant(Machine *machine, Process *process, bool *handled, After *after) { exit(machine, process); return Machine::initialState(); }
    virtual State *transformation(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Transformation>(machine, process); }
};

struct Encounter : State {
    virtual void enter(Machine *machine, Process *process) { process->enterEncounter(machine); }
    virtual s32 getId() { return STATE_ENCOUNTER; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactEncounter(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateEncounter(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawEncounter(machine); }
    virtual State *encounteredSequence(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->onEncounteredSequence(machine);
        return leaveFor<EncounteredSequence>(machine, process);
    }
};

struct EncounteredSequence : State {
    virtual void enter(Machine *machine, Process *process) {}
    virtual s32 getId() { return STATE_ENCOUNTERED_SEQUENCE; }
    virtual bool isChoice() { return true; }
    virtual State *choose(Machine *machine, Process *process)
    {
        bool handled;
        After after = 0;
        return stepSequence(machine, process, &handled, &after);
    }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactEncounteredSequence(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateEncounteredSequence(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawEncounteredSequence(machine); }
    virtual State *stepSequence(Machine *machine, Process *process, bool *handled, After *after)
    {
        switch (process->onStepSequence()) {
        case 0:
            return leaveFor<Approach>(machine, process);
        case 1:
            return leaveFor<Escape>(machine, process);
        case 2:
            return leaveFor<Impulse>(machine, process);
        case 3:
            return leaveFor<Test>(machine, process);
        default:
            return 0;
        }
    }
};

struct Escape : State {
    virtual void enter(Machine *machine, Process *process) { process->enterEscape(machine); }
    virtual s32 getId() { return STATE_ESCAPE; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactEscape(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateEscape(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawEscape(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Idle>(machine, process); }
    virtual State *stepSequence(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<EncounteredSequence>(machine, process); }
};

struct Idle : State {
    virtual void enter(Machine *machine, Process *process) { process->enterIdle(machine); }
    virtual s32 getId() { return STATE_IDLE; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactIdle(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateIdle(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawIdle(machine); }
    virtual State *appearance(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Appearance>(machine, process); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
    virtual State *encounter(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Encounter>(machine, process); }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Idle>(machine, process); }
    virtual State *look(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->onLook(machine);
        return 0;
    }
};

struct Impulse : State {
    virtual void enter(Machine *machine, Process *process) { process->enterImpulse(machine); }
    virtual s32 getId() { return STATE_IMPULSE; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactImpulse(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateImpulse(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawImpulse(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
    virtual State *stepSequence(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<EncounteredSequence>(machine, process); }
};

struct Test : State {
    virtual void enter(Machine *machine, Process *process) { process->enterTest(machine); }
    virtual s32 getId() { return STATE_TEST; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactTest(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateTest(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawTest(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *destruction(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Destruction>(machine, process); }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Idle>(machine, process); }
    virtual State *stepSequence(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<EncounteredSequence>(machine, process); }
};

struct Transformation : State {
    virtual void enter(Machine *machine, Process *process) { process->enterTransformation(machine); }
    virtual s32 getId() { return STATE_TRANSFORMATION; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactTransformation(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateTransformation(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawTransformation(machine); }
    virtual State *encounter(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Encounter>(machine, process); }
    virtual State *encounteredSequence(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->onEncounteredSequence(machine);
        return leaveFor<EncounteredSequence>(machine, process);
    }
};

} // namespace zak_pow
} // namespace enemy

#endif
