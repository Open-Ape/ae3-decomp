#ifndef GAME_ENEMIES_GND_IDLE_H
#define GAME_ENEMIES_GND_IDLE_H

/*
 * What an enemy on foot does while it has not noticed the player. The column ambush_type of its profile says it in Japanese (the first
 * letter counts), an option of the same name can change it. It is a small state machine of its own beside the one of the enemy; the
 * names of its states and events are original:
 *
 *   change   goes to the state for Idle::kind; whoever sends it sets the kind first
 *   jump     only in Ambush: the enemy jumps out of its hiding place (GroundBehavior_jumpOutOfAmbush)
 */
#include "game/enemies/state_machine.h"
#include "game/types.h"

namespace enemy {

struct GroundBehavior;

namespace idle {

enum StateId {
    STATE_AMBUSH = 1,
    STATE_CHANGE = 2,       /* only chooses the next one */
    STATE_PATROL = 3,
    STATE_SPECIAL = 4,
    STATE_STOP = 5,
    STATE_WANDER = 6,
    STATE_WATCH = 7
};

enum Event {
    EVENT_CHANGE = 1,
    EVENT_JUMP = 2
};

struct Process;
struct State;
struct Machine;

/* What a transition can leave behind, see state_machine.h; not used here. */
typedef void (Process::*After)(Machine *machine);

/* The functions that the states call. */
struct Process {
    virtual s32 updateAmbush(Machine *machine) { return 0; }                /* 0x00 */
    virtual s32 updateChange(Machine *machine) { return 0; }                /* 0x04 */
    virtual s32 updatePatrol(Machine *machine) { return 0; }                /* 0x08 */
    virtual s32 updateSpecial(Machine *machine) { return 0; }               /* 0x0C */
    virtual s32 updateStop(Machine *machine) { return 0; }                  /* 0x10 */
    virtual s32 updateWander(Machine *machine) { return 0; }                /* 0x14 */
    virtual s32 updateWatch(Machine *machine) { return 0; }                 /* 0x18 */
    virtual const char *getName() { return ""; }                            /* 0x1C */
    virtual void onUnhandled(s32 state, s32 event) {}                       /* 0x20 */
    virtual s32 getKind() { return 0; }                                     /* 0x24: for the state Change */
    virtual s32 onAttached(Machine *machine) { return 0; }                  /* 0x28: a machine gets this object */
    virtual s32 onJump(Machine *machine) { return 0; }                      /* 0x2C */
    virtual s32 update(Machine *machine) { return 0; }                      /* 0x30 */
    virtual ~Process() throw() {}                                           /* 0x34, 0x38 */
};

/* A state: an object without data (state_machine.h). */
struct State {
    virtual void enter(Machine *machine, Process *process) {}
    virtual void exit(Machine *machine, Process *process) {}
    virtual s32 getId() = 0;                                                /* 0x08 */
    virtual bool isChoice() { return false; }
    virtual State *choose(Machine *machine, Process *process) { return 0; }
    virtual s32 update(Machine *machine, Process *process) = 0;    /* 0x14 */

    /* The events. What a state does not know is reported to the process and changes nothing. */
    virtual State *change(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_CHANGE); }
    virtual State *jump(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_JUMP); }

    State *unhandled(Process *process, bool *handled, s32 event)
    {
        *handled = false;
        process->onUnhandled(getId(), event);
        return 0;
    }
    template <class Next> State *leaveFor(Machine *machine, Process *process)
    {
        exit(machine, process);
        return stateObject<State, Next>();
    }
};

struct Tracer {
    virtual bool mayEnter(Machine *machine, s32 from, s32 to) { return true; }
    virtual void entered(Machine *machine, s32 from, s32 to, bool done) {}
    virtual bool mayDispatch(Machine *machine, s32 state, s32 event) { return true; }
    virtual void dispatched(Machine *machine, s32 state, s32 event, bool allowed, bool handled) {}
};

/* Writes the names of the events and states into the log. */
struct LogTracer : Tracer {
    s32 *depth;             /* how many events are being handled at the moment */

    LogTracer(s32 *counter) : depth(counter) {}
    virtual void entered(Machine *machine, s32 from, s32 to, bool done);
    virtual bool mayDispatch(Machine *machine, s32 state, s32 event);
    virtual void dispatched(Machine *machine, s32 state, s32 event, bool allowed, bool handled);
};

extern "C" {
s32 enemy_idle_Machine_dispatch(Machine *machine, s32 event);             /* sends an event; returns whether the state knew it */
}

struct Machine {
    Process *process;
    State *state;
    Tracer *tracer;         /* never 0 */

    Machine() throw() : process(0)
    {
        Tracer *none = 0;   /* matching device: a variable, so that the test in setTracer is still there in the first pass. */
        setTracer(none);
        state = initialState();
    }
    void setTracer(Tracer *newTracer)
    {
        static Tracer nobody;
        tracer = newTracer ? newTracer : &nobody;
    }
    static State *initialState();                /* Change */
    /* As in state_machine.h: enter goes to a state, dispatch hands an event to the present one. */
    bool enter(State *next);
    bool dispatch(s32 event);
    Process *getProcess() { return process; }

    bool none(After *after) { return false; }
    bool change(After *after);
    bool jump(After *after);

    void attach(Process *newProcess)
    {
        process = newProcess;
        newProcess->onAttached(this);
    }
    void update() { process->update(this); }
};                          /* 0x0C */

} // namespace idle

struct Idle : idle::Process {
    /* The place in the list of the Japanese words: how it waits. */
    enum Kind {
        KIND_WANDER = 0,    /* goes about without an aim */
        KIND_STOP = 1,      /* stands still. Such an enemy also stays where it is when it attacks */
        KIND_PATROL = 2,    /* the group "march": goes from point to point of a way; the others keep their distance from the leader */
        KIND_AMBUSH = 3,    /* lies hidden until the player comes near or the leader is awake */
        KIND_WATCH = 4,     /* the same as KIND_WANDER */
        KIND_SPECIAL = 5    /* does nothing of its own */
    };

    GroundBehavior *behavior;               /* 0x04 */
    s32 kind;                               /* 0x08: Kind; -1: the word is not in the list */

    Idle(GroundBehavior *owner) : behavior(owner), kind(KIND_WANDER) {}
    /* An enemy that stands still keeps doing so. */
    void setKind(s32 newKind)
    {
        if (kind != KIND_STOP)
            kind = newKind;
    }

    virtual s32 updateAmbush(idle::Machine *machine);
    virtual const char *getName();
    virtual s32 getKind();
    virtual s32 onJump(idle::Machine *machine);
    virtual s32 update(idle::Machine *machine);
    virtual ~Idle() throw();
};                                          /* 0x0C */

} // namespace enemy

#endif
