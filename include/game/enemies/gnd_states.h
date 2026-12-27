#ifndef GAME_ENEMIES_GND_STATES_H
#define GAME_ENEMIES_GND_STATES_H

#include "game/enemies/state_machine.h"

/*
 * The states of the enemies on foot, zak_gnd_...: all types that EnemyEntity_create does not know by name.
 *
 * What each class here is for: state_machine.h. The names of the states and events are the original ones, from the tables of the tracer.
 */
namespace enemy {
namespace zak_gnd {

enum StateId {
    STATE_APPEARANCE = 1,
    STATE_APPROACH = 2,
    STATE_ATTACK = 3,
    STATE_BASIC = 4,
    STATE_DAMAGE = 5,
    STATE_DANCE = 6,
    STATE_ENCOUNTERED_SEQUENCE = 7,
    STATE_ESCAPE = 8,
    STATE_GHOST = 9,
    STATE_HOVER = 10,
    STATE_IDLE = 11,
    STATE_IMPULSE = 12,
    STATE_LEAVE = 13,
    STATE_PROVOKE = 14,
    STATE_PUPPET = 15,
    STATE_TEST = 16
};

enum Event {
    EVENT_APPEARANCE = 1,
    EVENT_APPROACH = 2,
    EVENT_ATTACK = 3,
    EVENT_DAMAGE = 4,
    EVENT_DANCE = 5,
    EVENT_DIE = 6,
    EVENT_ENCOUNTER = 7,
    EVENT_ENCOUNTERED_SEQUENCE = 8,
    EVENT_FINISH_DANCE = 9,
    EVENT_HOVER = 10,
    EVENT_IDLE = 11,
    EVENT_IMPULSE = 12,
    EVENT_LOOK = 13,
    EVENT_PROVOKE = 14,
    EVENT_PUPPET = 15,
    EVENT_RESET = 16,
    EVENT_STEP_SEQUENCE = 17,
    EVENT_STOP = 18
};

struct Process;
struct State;
struct Machine;
struct Tracer;

/* What a transition can leave behind: a method of the process that runs when the new state has been entered. */
typedef void (Process::*After)(Machine *machine);

/*
 * The enemy itself (original name "Behavior"): the data are in the class below this one, the functions that do nothing are here.
 * The states call them: one for each state and pass, one when a state begins, and some when an event arrives.
 */
struct Process {
    virtual s32 interactAppearance(Machine *machine);                       /* 0x00 */
    virtual s32 interactApproach(Machine *machine) { return 0; }            /* 0x04 */
    virtual s32 interactAttack(Machine *machine) { return 0; }              /* 0x08 */
    virtual s32 interactBasic(Machine *machine) { return 0; }               /* 0x0C */
    virtual s32 interactDamage(Machine *machine) { return 0; }              /* 0x10 */
    virtual s32 interactDance(Machine *machine) { return 0; }               /* 0x14 */
    virtual s32 interactEncounteredSequence(Machine *machine) { return 0; } /* 0x18 */
    virtual s32 interactEscape(Machine *machine) { return 0; }              /* 0x1C */
    virtual s32 interactGhost(Machine *machine) { return 0; }               /* 0x20 */
    virtual s32 interactHover(Machine *machine) { return 0; }               /* 0x24 */
    virtual s32 interactIdle(Machine *machine) { return 0; }                /* 0x28 */
    virtual s32 interactImpulse(Machine *machine) { return 0; }             /* 0x2C */
    virtual s32 interactLeave(Machine *machine) { return 0; }               /* 0x30 */
    virtual s32 interactProvoke(Machine *machine) { return 0; }             /* 0x34 */
    virtual s32 interactPuppet(Machine *machine) { return 0; }              /* 0x38 */
    virtual s32 interactTest(Machine *machine) { return 0; }                /* 0x3C */
    virtual s32 updateAppearance(Machine *machine) { return 0; }            /* 0x40 */
    virtual s32 updateApproach(Machine *machine) { return 0; }              /* 0x44 */
    virtual s32 updateAttack(Machine *machine) { return 0; }                /* 0x48 */
    virtual s32 updateBasic(Machine *machine) { return 0; }                 /* 0x4C */
    virtual s32 updateDamage(Machine *machine) { return 0; }                /* 0x50 */
    virtual s32 updateDance(Machine *machine) { return 0; }                 /* 0x54 */
    virtual s32 updateEncounteredSequence(Machine *machine) { return 0; }   /* 0x58 */
    virtual s32 updateEscape(Machine *machine) { return 0; }                /* 0x5C */
    virtual s32 updateGhost(Machine *machine) { return 0; }                 /* 0x60 */
    virtual s32 updateHover(Machine *machine) { return 0; }                 /* 0x64 */
    virtual s32 updateIdle(Machine *machine) { return 0; }                  /* 0x68 */
    virtual s32 updateImpulse(Machine *machine) { return 0; }               /* 0x6C */
    virtual s32 updateLeave(Machine *machine) { return 0; }                 /* 0x70 */
    virtual s32 updateProvoke(Machine *machine) { return 0; }               /* 0x74 */
    virtual s32 updatePuppet(Machine *machine) { return 0; }                /* 0x78 */
    virtual s32 updateTest(Machine *machine) { return 0; }                  /* 0x7C */
    virtual s32 preDrawAppearance(Machine *machine) { return 0; }           /* 0x80 */
    virtual s32 preDrawApproach(Machine *machine) { return 0; }             /* 0x84 */
    virtual s32 preDrawAttack(Machine *machine) { return 0; }               /* 0x88 */
    virtual s32 preDrawBasic(Machine *machine) { return 0; }                /* 0x8C */
    virtual s32 preDrawDamage(Machine *machine) { return 0; }               /* 0x90 */
    virtual s32 preDrawDance(Machine *machine) { return 0; }                /* 0x94 */
    virtual s32 preDrawEncounteredSequence(Machine *machine) { return 0; }  /* 0x98 */
    virtual s32 preDrawEscape(Machine *machine) { return 0; }               /* 0x9C */
    virtual s32 preDrawGhost(Machine *machine) { return 0; }                /* 0xA0 */
    virtual s32 preDrawHover(Machine *machine) { return 0; }                /* 0xA4 */
    virtual s32 preDrawIdle(Machine *machine) { return 0; }                 /* 0xA8 */
    virtual s32 preDrawImpulse(Machine *machine) { return 0; }              /* 0xAC */
    virtual s32 preDrawLeave(Machine *machine) { return 0; }                /* 0xB0 */
    virtual s32 preDrawProvoke(Machine *machine) { return 0; }              /* 0xB4 */
    virtual s32 preDrawPuppet(Machine *machine) { return 0; }               /* 0xB8 */
    virtual s32 preDrawTest(Machine *machine) { return 0; }                 /* 0xBC */
    virtual const char *getName() { return ""; }                            /* 0xC0 */
    virtual void onUnhandled(s32 state, s32 event) {}                       /* 0xC4 */
    virtual s32 enterAppearance(Machine *machine) { return 0; }             /* 0xC8 */
    virtual s32 enterApproach(Machine *machine) { return 0; }               /* 0xCC */
    virtual s32 enterAttack(Machine *machine) { return 0; }                 /* 0xD0 */
    virtual s32 enterBasic(Machine *machine) { return 0; }                  /* 0xD4 */
    virtual s32 enterDamage(Machine *machine) { return 0; }                 /* 0xD8 */
    virtual s32 enterDance(Machine *machine) { return 0; }                  /* 0xDC */
    virtual s32 onDie(Machine *machine) { return 0; }                       /* 0xE0 */
    virtual s32 onStop(Machine *machine) { return 0; }                      /* 0xE4 */
    virtual s32 onEncounterInIdle(Machine *machine) { return 0; }           /* 0xE8 */
    virtual s32 enterEscape(Machine *machine) { return 0; }                 /* 0xEC */
    virtual s32 onFinishDance(Machine *machine) { return 0; }               /* 0xF0 */
    virtual s32 enterGhost(Machine *machine) { return 0; }                  /* 0xF4 */
    virtual s32 enterHover(Machine *machine) { return 0; }                  /* 0xF8 */
    virtual s32 enterIdle(Machine *machine) { return 0; }                   /* 0xFC */
    virtual s32 enterImpulse(Machine *machine) { return 0; }                /* 0x100 */
    virtual s32 start(Machine *machine) { return 0; }                       /* 0x104 */
    virtual s32 interact(Machine *machine) { return 0; }                    /* 0x108 */
    virtual s32 enterLeave(Machine *machine) { return 0; }                  /* 0x10C */
    virtual s32 onLook(Machine *machine) { return 0; }                      /* 0x110 */
    virtual s32 enterProvoke(Machine *machine) { return 0; }                /* 0x114 */
    virtual s32 enterPuppet(Machine *machine) { return 0; }                 /* 0x118 */
    virtual s32 onEncounteredSequence(Machine *machine) { return 0; }       /* 0x11C */
    virtual s32 update(Machine *machine) { return 0; }                      /* 0x120 */
    virtual s32 onStepSequence() { return 0; }                              /* 0x124 */
    virtual s32 onEncounter(Machine *machine) { return 0; }                 /* 0x128 */
    virtual s32 enterTest(Machine *machine) { return 0; }                   /* 0x12C */
    virtual s32 preDraw(Machine *machine) { return 0; }                     /* 0x130 */
    virtual ~Process() throw() {}                /* 0x134, 0x138 */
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

    static State *initialState();                /* Basic */
    void setTracer(Tracer *tracer);              /* 0: none */
    /* Enters a state. A state that only chooses is asked for the next one until one can stay. 0: stay in the present one. */
    bool enter(State *next);
    /* Hands an event to the present state; false if it does not know it. */
    bool dispatch(s32 event);
    Process *getProcess() { return process; }

    /* One for each event; dispatch finds them in a table. */
    bool none(After *after) { return false; }
    bool appearance(After *after);
    bool approach(After *after);
    bool attack(After *after);
    bool damage(After *after);
    bool dance(After *after);
    bool die(After *after);
    bool encounter(After *after);
    bool encounteredSequence(After *after);
    bool finishDance(After *after);
    bool hover(After *after);
    bool idle(After *after);
    bool impulse(After *after);
    bool look(After *after);
    bool provoke(After *after);
    bool puppet(After *after);
    bool reset(After *after);
    bool stepSequence(After *after);
    bool stop(After *after);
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
    virtual State *approach(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_APPROACH); }
    virtual State *attack(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_ATTACK); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_DAMAGE); }
    virtual State *dance(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_DANCE); }
    virtual State *die(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_DIE); }
    virtual State *encounter(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_ENCOUNTER); }
    virtual State *encounteredSequence(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_ENCOUNTERED_SEQUENCE); }
    virtual State *finishDance(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_FINISH_DANCE); }
    virtual State *hover(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_HOVER); }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_IDLE); }
    virtual State *impulse(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_IMPULSE); }
    virtual State *look(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_LOOK); }
    virtual State *provoke(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_PROVOKE); }
    virtual State *puppet(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_PUPPET); }
    virtual State *reset(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_RESET); }
    virtual State *stepSequence(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_STEP_SEQUENCE); }
    virtual State *stop(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_STOP); }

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
struct Attack;
struct Basic;
struct Damage;
struct Dance;
struct EncounteredSequence;
struct Escape;
struct Ghost;
struct Hover;
struct Idle;
struct Impulse;
struct Leave;
struct Provoke;
struct Puppet;
struct Test;

struct Appearance : State {
    virtual void enter(Machine *machine, Process *process) { process->enterAppearance(machine); }
    virtual s32 getId() { return STATE_APPEARANCE; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactAppearance(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateAppearance(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawAppearance(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Idle>(machine, process); }
};

struct Approach : State {
    virtual void enter(Machine *machine, Process *process) { process->enterApproach(machine); }
    virtual s32 getId() { return STATE_APPROACH; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactApproach(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateApproach(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawApproach(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *dance(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Dance>(machine, process); }
    virtual State *encounter(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->onEncounter(machine);
        return leaveFor<EncounteredSequence>(machine, process);
    }
    virtual State *encounteredSequence(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->onEncounteredSequence(machine);
        return leaveFor<EncounteredSequence>(machine, process);
    }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Idle>(machine, process); }
    virtual State *provoke(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Provoke>(machine, process); }
    virtual State *stepSequence(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<EncounteredSequence>(machine, process); }
    virtual State *stop(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->onStop(machine);
        return 0;
    }
};

struct Attack : State {
    virtual void enter(Machine *machine, Process *process) { process->enterAttack(machine); }
    virtual s32 getId() { return STATE_ATTACK; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactAttack(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateAttack(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawAttack(machine); }
    virtual State *attack(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Attack>(machine, process); }
    virtual State *stepSequence(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Idle>(machine, process); }
};

struct Basic : State {
    virtual void enter(Machine *machine, Process *process) { process->enterBasic(machine); }
    virtual s32 getId() { return STATE_BASIC; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactBasic(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateBasic(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawBasic(machine); }
    virtual State *appearance(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Appearance>(machine, process); }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Idle>(machine, process); }
    virtual State *reset(Machine *machine, Process *process, bool *handled, After *after) { exit(machine, process); return Machine::initialState(); }
};

struct Damage : State {
    virtual void enter(Machine *machine, Process *process) { process->enterDamage(machine); }
    virtual s32 getId() { return STATE_DAMAGE; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactDamage(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateDamage(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawDamage(machine); }
    virtual State *approach(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Approach>(machine, process); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *die(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->onDie(machine);
        return leaveFor<Ghost>(machine, process);
    }
    virtual State *hover(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Hover>(machine, process); }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Idle>(machine, process); }
    virtual State *impulse(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Impulse>(machine, process); }
    virtual State *stepSequence(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<EncounteredSequence>(machine, process); }
};

struct Dance : State {
    virtual void enter(Machine *machine, Process *process) { process->enterDance(machine); }
    virtual s32 getId() { return STATE_DANCE; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactDance(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateDance(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawDance(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *finishDance(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->onFinishDance(machine);
        return 0;
    }
    virtual State *hover(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Hover>(machine, process); }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Idle>(machine, process); }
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
        case 4:
            return leaveFor<Leave>(machine, process);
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
    virtual State *dance(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Dance>(machine, process); }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Idle>(machine, process); }
    virtual State *stepSequence(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<EncounteredSequence>(machine, process); }
};

struct Ghost : State {
    virtual void enter(Machine *machine, Process *process) { process->enterGhost(machine); }
    virtual s32 getId() { return STATE_GHOST; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactGhost(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateGhost(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawGhost(machine); }
};

struct Hover : State {
    virtual void enter(Machine *machine, Process *process) { process->enterHover(machine); }
    virtual s32 getId() { return STATE_HOVER; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactHover(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateHover(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawHover(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
#ifndef VERSION_SCPS_15096
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Idle>(machine, process); }
#endif
    virtual State *stepSequence(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<EncounteredSequence>(machine, process); }
};

struct Idle : State {
    virtual void enter(Machine *machine, Process *process) { process->enterIdle(machine); }
    virtual s32 getId() { return STATE_IDLE; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactIdle(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateIdle(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawIdle(machine); }
    virtual State *appearance(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Appearance>(machine, process); }
    virtual State *attack(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Attack>(machine, process); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *dance(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Dance>(machine, process); }
    virtual State *encounter(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->onEncounterInIdle(machine);
        return 0;
    }
    virtual State *encounteredSequence(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->onEncounteredSequence(machine);
        return leaveFor<EncounteredSequence>(machine, process);
    }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Idle>(machine, process); }
    virtual State *look(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->onLook(machine);
        return 0;
    }
    virtual State *puppet(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Puppet>(machine, process); }
    virtual State *reset(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->enterIdle(machine);
        return 0;
    }
    virtual State *stop(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->onStop(machine);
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
    virtual State *dance(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Dance>(machine, process); }
    virtual State *hover(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Hover>(machine, process); }
    virtual State *stepSequence(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<EncounteredSequence>(machine, process); }
};

struct Leave : State {
    virtual void enter(Machine *machine, Process *process) { process->enterLeave(machine); }
    virtual s32 getId() { return STATE_LEAVE; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactLeave(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateLeave(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawLeave(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *die(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->onDie(machine);
        return leaveFor<Ghost>(machine, process);
    }
};

struct Provoke : State {
    virtual void enter(Machine *machine, Process *process) { process->enterProvoke(machine); }
    virtual s32 getId() { return STATE_PROVOKE; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactProvoke(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateProvoke(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawProvoke(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *dance(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Dance>(machine, process); }
    virtual State *encounter(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->onEncounter(machine);
        return leaveFor<EncounteredSequence>(machine, process);
    }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Idle>(machine, process); }
    virtual State *provoke(Machine *machine, Process *process, bool *handled, After *after)
    {
        process->enterProvoke(machine);
        return 0;
    }
    virtual State *stepSequence(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<EncounteredSequence>(machine, process); }
};

struct Puppet : State {
    virtual void enter(Machine *machine, Process *process) { process->enterPuppet(machine); }
    virtual s32 getId() { return STATE_PUPPET; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactPuppet(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updatePuppet(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawPuppet(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *dance(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Dance>(machine, process); }
    virtual State *reset(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Idle>(machine, process); }
};

struct Test : State {
    virtual void enter(Machine *machine, Process *process) { process->enterTest(machine); }
    virtual s32 getId() { return STATE_TEST; }
    virtual s32 interact(Machine *machine, Process *process) { return process->interactTest(machine); }
    virtual s32 update(Machine *machine, Process *process) { return process->updateTest(machine); }
    virtual s32 preDraw(Machine *machine, Process *process) { return process->preDrawTest(machine); }
    virtual State *damage(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Damage>(machine, process); }
    virtual State *dance(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Dance>(machine, process); }
    virtual State *idle(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<Idle>(machine, process); }
    virtual State *stepSequence(Machine *machine, Process *process, bool *handled, After *after) { return leaveFor<EncounteredSequence>(machine, process); }
};

} // namespace zak_gnd
} // namespace enemy

#endif
