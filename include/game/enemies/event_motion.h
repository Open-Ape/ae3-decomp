#ifndef GAME_ENEMIES_EVENT_MOTION_H
#define GAME_ENEMIES_EVENT_MOTION_H

/*
 * EventMotion: plays a motion of an enemy on foot and sends an event to the enemy's state machine when it is over. So a state ends
 * with its motion:
 *
 *   play(MOTION_PROVOKE, zak_gnd::EVENT_IDLE)      shows the motion PROVOKE, then the enemy goes over into the state Idle
 *
 * It is no action (action.h), but it has a small state machine of its own in the same style. The names of its states and events are
 * ours; in the executable they have none.
 */
#include "game/enemies/state_machine.h"
#include "game/enemies/gnd_states.h"
#include "game/enemies/puppet.h"

struct AnimClip;

namespace enemy {

/* The number of the state in which a machine is: machine->state->getId().
 * matching device: written out as a call through the table of virtual functions, because retail reads the pointer twice, once through
 * the machine and once through its owner: state is always machine->state. */
template <class Machine, class State>
static inline s32 stateIdOf(Machine *machine, State *const &state)
{
    typedef s32 (*GetId)(void *);
    enum { GET_ID = 2 };                    /* its place in the table */
    const GetId *functions = *(const GetId *const *)*(void *const volatile *)&machine->state;
    return functions[GET_ID](state);
}

/* The same where the machine is reached through other objects: both reads take the same way. */
template <class State>
static inline s32 idOf(State *const &state)
{
    typedef s32 (*GetId)(void *);
    enum { GET_ID = 2 };
    const GetId *functions = *(const GetId *const *)*(State *const volatile *)&state;
    return functions[GET_ID](state);
}

struct GroundEnemy;

namespace event_motion {

enum StateId {
    STATE_LAST = 1,         /* the motion plays; only its end or stop is waited for. Only by the event 1, which nobody sends */
    STATE_IDLE = 2,
    STATE_PLAYING = 3
};

enum Event {
    EVENT_UNKNOWN_1 = 1,
    EVENT_OVER = 2,         /* the motion gave the signal ONESHOT: sends the event to the enemy */
    EVENT_END_CLIP = 3,     /* the present clip is to end now; nobody sends it either */
    EVENT_PLAY = 4,         /* from Idle to Playing if there is a motion */
    EVENT_STOP = 5          /* back to Idle; nothing is sent to the enemy, and the motion itself goes on */
};

struct Process;
struct State;
struct Machine;

/* What a transition can leave behind, see state_machine.h; not used here. */
typedef void (Process::*After)(Machine *machine);

/* The functions that the states call. */
struct Process {
    virtual s32 updateLast(Machine *machine) { return 0; }                  /* 0x00 */
    virtual s32 updateIdle(Machine *machine) { return 0; }                  /* 0x04 */
    virtual s32 updatePlaying(Machine *machine) { return 0; }               /* 0x08 */
    virtual const char *getName() { return ""; }                            /* 0x0C */
    virtual void onUnhandled(s32 state, s32 event) = 0;                     /* 0x10 */
    virtual s32 sendEvent(Machine *machine) = 0;    /* 0x14: not 0: the enemy did not take it; only then the state becomes Idle */
    virtual s32 onAttached(Machine *machine) = 0;                           /* 0x18: a machine gets this object */
    virtual s32 endClip(Machine *machine) = 0;                              /* 0x1C */
    virtual s32 play(Machine *machine) = 0;                                 /* 0x20: 0: the enemy has no such motion */
    virtual s32 mayStop(Machine *machine) = 0;                              /* 0x24 */
    virtual s32 update(Machine *machine) = 0;                               /* 0x28 */
    virtual ~Process() throw() {}                                           /* 0x2C, 0x30 */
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
    virtual State *waitForLast(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_UNKNOWN_1); }
    virtual State *over(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_OVER); }
    virtual State *endClip(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_END_CLIP); }
    virtual State *play(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_PLAY); }
    virtual State *stop(Machine *machine, Process *process, bool *handled, After *after) { return unhandled(process, handled, EVENT_STOP); }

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

extern "C" {
s32 enemy_event_motion_Machine_dispatch(Machine *machine, s32 event);             /* sends an event; returns whether the state knew it */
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
    static State *initialState();                /* Idle */
    /* As in state_machine.h: enter goes to a state, dispatch hands an event to the present one. */
    bool enter(State *next);
    bool dispatch(s32 event);
    Process *getProcess() { return process; }

    bool none(After *after) { return false; }
    bool waitForLast(After *after);
    bool over(After *after);
    bool endClip(After *after);
    bool play(After *after);
    bool stop(After *after);

    void attach(Process *newProcess)
    {
        process = newProcess;
        newProcess->onAttached(this);
    }
    void update() { process->update(this); }
};                          /* 0x0C */

} // namespace event_motion

struct EventMotion : event_motion::Process {
    /* Listens to the puppet while the motion plays. */
    struct Signals : PuppetListener {
        EventMotion *motion;                /* 0x04 (0x0C) */
        GroundEnemy *enemy;                 /* 0x08 (0x10) */
        event_motion::Machine *machine;     /* 0x0C (0x14) */

        virtual void onSignal(Puppet *puppet, s32 count, const char **words);
        virtual void onMotionSet(Puppet *puppet, s32 layers);
    };

    GroundEnemy *enemy;                     /* 0x04 */
    Signals signals;                        /* 0x08 */
    u8 pad18[0x1C - 0x18];
    event_motion::Machine *machine;         /* 0x1C */
    EventMotion *self;                      /* 0x20 */
    zak_gnd::Machine *receiver;             /* 0x24: who gets the event */
    s32 event;                              /* 0x28: zak_gnd::Event; 0: none, for motions that go on without end */
    const AnimClip *clips;                  /* 0x2C: the motion; 0: the enemy has none of this kind */

    EventMotion(GroundEnemy *enemy) throw();
    virtual void onUnhandled(s32 state, s32 event);
    virtual s32 sendEvent(event_motion::Machine *machine);
    virtual s32 onAttached(event_motion::Machine *machine);
    virtual s32 endClip(event_motion::Machine *machine);
    virtual s32 play(event_motion::Machine *machine);
    virtual s32 mayStop(event_motion::Machine *machine);
    virtual s32 update(event_motion::Machine *machine);

    inline void setMotion(s32 number);      /* Motion, gnd_enemy.h; the caller has stopped it before */
};                                          /* 0x30 */

} // namespace enemy

#endif
