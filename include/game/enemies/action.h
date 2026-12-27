#ifndef GAME_ENEMIES_ACTION_H
#define GAME_ENEMIES_ACTION_H

/*
 * Actions: the small jobs of an enemy, which run side by side: wait, move to a point, play a motion, flash red. The process of an
 * enemy (its data and what it does in each state) has some of them as members and starts them when it enters a state.
 *
 *   enemy::Move move;                          the action: what is to be done, and how far it is
 *   enemy::ActionMachine moveMachine;          { &move, the state Idle, a tracer }: whether it runs
 *
 *   move.puppet = puppet;                      fill in what it needs
 *   move.begin(speed, 0.0f, 0.0f);
 *   enemy_ActionMachine_dispatch(&moveMachine, enemy::ACTION_REQUEST);
 *   move.update(&moveMachine);                 once in each frame, whether it runs or not
 *
 * A machine has two states. Each frame it calls the functions of the state in which it is:
 *
 *   Idle --request--> Busy                     tryStart must allow it
 *   Busy --complete-> Idle                     tryComplete must allow it, then onCompleted. The action itself sends the event
 *   Busy --cancel---> Idle                     tryCancel must allow it, then onCancelled
 *   Busy --request--> Busy                     only onRequestedAgain
 *
 * The listener of an action learns of the beginning and the end: by it a process goes on when an action is over.
 *
 * "Busy", "Idle", the names of the events and the names of the actions are original.
 */

#include "game/types.h"
#include "game/enemies/enemy_matrix.h"
#include "game/enemies/puppet.h"

namespace enemy {

struct Action;
struct ActionMachine;
struct ActionState;

/* The events of an action machine. */
enum ActionEvent {
    ACTION_CANCEL = 1,
    ACTION_COMPLETE = 2,
    ACTION_REQUEST = 3
};

/* The numbers of its states. */
enum ActionStateId {
    ACTION_BUSY = 1,
    ACTION_IDLE = 2
};

/* What an event has called after the transition: onCancelled or onCompleted. */
typedef s32 (Action::*ActionFollowUp)(ActionMachine *machine);

/* A state of the machine. The two states are objects without data that all machines share (action_machine.cpp). */
struct ActionState {
    virtual void enter(ActionMachine *machine, Action *action) {}       /* 0x00 */
    virtual void exit(ActionMachine *machine, Action *action) {}        /* 0x04 */
    virtual s32 getId() = 0;                                            /* 0x08: ActionStateId */
    virtual s32 isChoice() { return 0; }                                /* 0x0C: 1: only chooses another one; never here */
    virtual ActionState *choose(ActionMachine *machine, Action *action) { return 0; } /* 0x10: the state that such a one chooses */
    virtual s32 interact(ActionMachine *machine, Action *action) = 0;  /* 0x14: the three passes of a frame, result not used */
    virtual s32 update(ActionMachine *machine, Action *action) = 0;    /* 0x18 */
    virtual s32 preDraw(ActionMachine *machine, Action *action) = 0;   /* 0x1C */
    /* The three events. The result is the next state or 0. handled is set to false if the state has no use for the event. */
    virtual ActionState *cancel(ActionMachine *machine, Action *action, bool *handled, ActionFollowUp *followUp) = 0;   /* 0x20 */
    virtual ActionState *complete(ActionMachine *machine, Action *action, bool *handled, ActionFollowUp *followUp) = 0; /* 0x24 */
    virtual ActionState *request(ActionMachine *machine, Action *action, bool *handled, ActionFollowUp *followUp) = 0;  /* 0x28 */
};

/* Watches a machine. If the first or the third function returned 0, the transition or the event would not take place. States and events are given
 * by their numbers. This one does nothing. */
struct ActionTracer {
    virtual bool mayEnter(ActionMachine *machine, s32 from, s32 to);                                        /* 0x00 */
    virtual void entered(ActionMachine *machine, s32 from, s32 to, bool done) {}                            /* 0x04 */
    virtual bool mayDispatch(ActionMachine *machine, s32 state, s32 event) { return true; }                 /* 0x08 */
    virtual void dispatched(ActionMachine *machine, s32 state, s32 event, bool allowed, bool handled) {}    /* 0x0C */
};

/* Writes the names of the events and states into the log (state_machine.h). */
struct ActionLogTracer : ActionTracer {
    s32 *depth;                         /* 0x04: how many events are being handled at the moment */

    virtual void entered(ActionMachine *machine, s32 from, s32 to, bool done);
    virtual bool mayDispatch(ActionMachine *machine, s32 state, s32 event);
    virtual void dispatched(ActionMachine *machine, s32 state, s32 event, bool allowed, bool handled);
};

/* Whether an action runs. */
struct ActionMachine {
    Action *action;
    ActionState *state;
    ActionTracer *tracer;               /* never 0 */

    static ActionState *initialState(); /* Idle */
};                                      /* 0x0C */

/* Who wants to know when an action begins and ends. An action always has one: at first an object of this class, which does
 * nothing. */
struct ActionListener {
    virtual void onStart(ActionMachine *) {}      /* 0x00 */
    virtual void onComplete(ActionMachine *) {}   /* 0x04 */
    virtual void onCancel(ActionMachine *) {}     /* 0x08 */
};

/*
 * The base class of all actions. By itself it does nothing and never starts.
 *
 * The results of the functions for the passes are not used.
 */
struct Action {
    /* What the action does in the three passes of a frame while it runs and while it does not. */
    virtual s32 interactBusy(ActionMachine *) { return 0; }             /* 0x00 */
    virtual s32 interactIdle(ActionMachine *) { return 0; }             /* 0x04 */
    virtual s32 updateBusy(ActionMachine *) { return 0; }               /* 0x08 */
    virtual s32 updateIdle(ActionMachine *) { return 0; }               /* 0x0C */
    virtual s32 preDrawBusy(ActionMachine *) { return 0; }              /* 0x10 */
    virtual s32 preDrawIdle(ActionMachine *) { return 0; }              /* 0x14 */

    /* The original name of the class, for the tracer; the base class has none. */
    virtual const char *getName() { return ""; }                        /* 0x18 */

    /* The state had no use for the event: cancel or complete while nothing runs. */
    virtual void onIgnoredEvent(s32 state, s32 event) {}                /* 0x1C */

    /* After the transition to Idle. */
    virtual s32 onCancelled(ActionMachine *) { return 0; }              /* 0x20 */
    virtual s32 onCompleted(ActionMachine *) { return 0; }              /* 0x24 */
    /* A request while it runs already. */
    virtual s32 onRequestedAgain(ActionMachine *) { return 0; }         /* 0x28 */

    /* Before the transition to Idle; 0 forbids it. */
    virtual s32 tryCancel(ActionMachine *) { return 0; }                /* 0x2C */
    virtual s32 tryComplete(ActionMachine *) { return 0; }              /* 0x30 */
    /* When a machine gets this action in place of another one. No action does anything with it. */
    virtual s32 onAttached(ActionMachine *) { return 0; }               /* 0x34 */

    /* interact, update and preDraw: the three passes of a frame, called by the owner. They call the state, and the state calls
     * the functions above. */
    virtual s32 interact(ActionMachine *) { return 0; }                 /* 0x38 */
    /* Before the transition to Busy; 0 forbids it. Here an action begins. */
    virtual s32 tryStart(ActionMachine *) { return 0; }                 /* 0x3C */
    virtual s32 update(ActionMachine *) { return 0; }                   /* 0x40 */
    virtual s32 preDraw(ActionMachine *) { return 0; }                  /* 0x44 */

    virtual ~Action() {}                                                /* 0x48 */
};

/* The listener of an action that nobody gave one. Each class of actions has an object of its own. */
template <class Class>
inline ActionListener *getDefaultListener()
{
    static ActionListener nobody;
    return &nobody;
}

/* What update does in nearly all actions: calls the state of the machine. */
static inline s32 updateState(ActionMachine *machine)
{
    machine->state->update(machine, machine->action);
    return 0;
}

/* ---- The actions ---------------------------------------------------------------------------------------------------------
 * What tryStart, tryComplete and the others do for an action stands above, at Action. */

/* Waits, some times one after the other. The listener hears of the end of each time. */
struct Timer : Action {
    ActionListener *listener;           /* 0x04 */
    f32 duration;                       /* 0x08: seconds */
    f32 timeLeft;                       /* 0x0C: seconds; the owner sets it to duration for the first time */
    s32 repeats;                        /* 0x10: how many times are left; until this is 0 it starts itself again. Started with 0 it
                                         * counts below 0 and never stops */

    Timer();
    virtual const char *getName() { return "Timer"; }
    virtual s32 tryStart(ActionMachine *) { return 1; }
    virtual s32 tryComplete(ActionMachine *machine) { listener->onComplete(machine); return 1; }
    virtual s32 onCompleted(ActionMachine *) { return 0; }
    virtual s32 tryCancel(ActionMachine *) { return 1; }
    virtual s32 updateIdle(ActionMachine *machine);
    virtual s32 updateBusy(ActionMachine *machine);
    virtual s32 update(ActionMachine *machine) { return updateState(machine); }
};                                      /* 0x14 */

struct Move;

/* Where a Move goes. The process gives it one that follows the player or a path; an object of this class leaves the target as it
 * is. */
struct MoveGuide {
    virtual void update(Move *) {}                                      /* 0x00: once in each frame */
    virtual simd::Vector getTarget(Move *move);                         /* 0x04 */
    virtual s32 isOver(Move *) { return 0; }                            /* 0x08: not 0: the move is cancelled */
};

/* Moves the puppet to a point. */
struct Move : Action {
    /* The plane in which it moves: the difference in the third direction is left out. */
    enum Plane {
        PLANE_NONE = 0,                 /* moves in all three directions */
        PLANE_YZ = 1,
        PLANE_XZ = 2,                   /* level: what walks on the ground */
        PLANE_XY = 3
    };

    Puppet *puppet;                     /* 0x04 */
    u8 pad08[0x10 - 0x08];
    simd::Vector start;                 /* 0x10: where it began */
    simd::Vector target;                /* 0x20: where it goes */
    ActionListener *listener;           /* 0x30 */
    MoveGuide *guide;                   /* 0x34: gives target in each frame */
    f32 speed;                          /* 0x38: for each second */
    f32 maxSpeed;                       /* 0x3C */
    f32 acceleration;                   /* 0x40: for each second; 0: has maxSpeed at once */
    f32 deceleration;                   /* 0x44: with it the puppet slows down after the end of the action, without it it stops */
    f32 turnSpeed;                      /* 0x48: radians for each second; 0: turns at once */
    u8 pad4C[0x54 - 0x4C];
    f32 unknown_54;                     /* 0 */
    f32 unknown_58;                     /* 10, or 1000 with some targets; no function of this class reads it */
    s32 plane;                          /* 0x5C: Plane */
    f32 nearDistance;                   /* 0x60: square of a distance: once nearer than this, it is over when it comes no closer */
    f32 timeLeft;                       /* 0x64: seconds until it is over in any case; 0: no limit */
    bool endless;                       /* 0x68: does not complete, only cancel ends it */
    bool turnsPuppet;                   /* 0x69: turns the puppet to the target and moves the way it looks. false: moves straight
                                         * to the target, wherever it looks */
    bool paused;                        /* 0x6A: neither moves nor counts the time */
    bool backwards;                     /* 0x6B: the puppet turns its back to the target. Without turnsPuppet: moves away from it */
    f32 closest;                        /* 0x6C: square of the shortest distance so far, 0 while it was not yet near */

    Move();
    /* Sets the speeds, and as nearDistance the radius of the circle in which it can turn. */
    void begin(f32 newMaxSpeed, f32 newAcceleration, f32 newTurnSpeed);
    void limitToPlane(simd::Vector *offset, simd::Vector *direction);

    virtual const char *getName() { return "Move"; }
    virtual s32 onAttached(ActionMachine *machine);
    virtual s32 tryStart(ActionMachine *machine);
    virtual s32 tryComplete(ActionMachine *machine);
    virtual s32 onCompleted(ActionMachine *machine);
    virtual s32 tryCancel(ActionMachine *machine);
    virtual s32 updateIdle(ActionMachine *machine);
    virtual s32 updateBusy(ActionMachine *machine);
    virtual s32 update(ActionMachine *machine);
    virtual void onIgnoredEvent(s32 state, s32 event) {}
};                                      /* 0x70 */

/* Moves the puppet up and down like a jump; a Move beside it moves it along. The height is a parabola over the time. */
struct Jump : Action {
    enum End {
        END_AT_LANDING = 0,             /* after duration */
        END_AT_TOP = 1
    };

    Puppet *puppet;                     /* 0x04 */
    ActionListener *listener;           /* 0x08 */
    s32 end;                            /* 0x0C: End */
    f32 quadratic;                      /* 0x10: height = start + quadratic * t * t + linear * t, where t goes from 0 to 1 */
    f32 linear;                         /* 0x14 */
    f32 start;                          /* 0x18: height at the beginning */
    f32 duration;                       /* 0x1C: seconds; begin works it out */
    f32 time;                           /* 0x20: seconds since the beginning */
    u8 endless;                         /* 0x24: falls on after duration until somebody cancels it */

    Jump();
    /* From the height newStart to the height target. In the middle it is `height` above the straight line. gravity: units for
     * each second squared. */
    void begin(s32 newEndless, f32 newStart, f32 target, f32 height, f32 gravity);

    virtual const char *getName() { return "Jump"; }
    virtual s32 tryStart(ActionMachine *) { return 1; }
    virtual s32 tryComplete(ActionMachine *machine) { listener->onComplete(machine); return 1; }
    virtual s32 onCompleted(ActionMachine *) { return 0; }
    virtual s32 tryCancel(ActionMachine *) { return 1; }
    virtual s32 updateBusy(ActionMachine *machine);
    virtual s32 update(ActionMachine *machine) { return updateState(machine); }
};                                      /* 0x28 */

struct Anim;

/* What becomes of the signals of a motion that Anim does not know. An object of this class ignores them. */
struct SignalHandler {
    virtual void onSignal(Anim *, s32 count, const char **words) {}
};

/* Plays a sequence of motions. It is over when a motion sends the signal ONESHOT. */
struct Anim : Action {
    /* Listens to the puppet for the action. */
    struct Signals : PuppetListener {
        Anim *anim;                     /* 0x04 (0x0C) */
        ActionMachine *machine;         /* 0x08 (0x10): 0 before the first start */

        virtual void onSignal(Puppet *puppet, s32 count, const char **words);
        virtual void onMotionSet(Puppet *puppet, s32 layers);
    };

    Puppet *puppet;                     /* 0x04 */
    Signals signals;                    /* 0x08 */
    ActionListener *listener;           /* 0x14 */
    SignalHandler *signalHandler;       /* 0x18 */
    const PuppetClip *clip;             /* 0x1C: the sequence; one of the two, see usesRefs */
    const AnimClip *clipRef;            /* 0x20 */
    u32 layer;                          /* 0x24: 0, or 1 to mix it with the motion of layer 0 */
    bool now;                           /* 0x28: the first motion begins at once, not in the next update of the puppet */
    bool restarts;                      /* 0x29: it begins anew also if it plays already */
    bool usesRefs;                      /* 0x2A: clipRef is the sequence */

    Anim();
    virtual const char *getName() { return "Anim"; }
    virtual s32 onAttached(ActionMachine *machine);
    virtual s32 tryStart(ActionMachine *machine);
    virtual s32 onRequestedAgain(ActionMachine *machine);
    virtual s32 tryComplete(ActionMachine *machine);
    virtual s32 onCompleted(ActionMachine *machine);
    virtual s32 tryCancel(ActionMachine *machine);
    virtual s32 updateBusy(ActionMachine *machine);
    virtual s32 update(ActionMachine *machine);
};                                      /* 0x2C */

/* Lets the puppet flash red and white after a hit, for 11 frames. */
struct Flash : Action {
    Puppet *puppet;                     /* 0x04 */
    ActionListener *listener;           /* 0x08 */
    s32 step;                           /* 0x0C: the next one of the seven colors */
    s32 framesLeft;                     /* 0x10: of the present color */
    f32 density;                        /* 0x14: how strongly the colors cover the puppet */

    Flash();
    void begin(f32 newDensity);

    virtual const char *getName() { return "Flash"; }
    virtual s32 tryStart(ActionMachine *) { return 1; }
    virtual s32 tryComplete(ActionMachine *machine) { listener->onComplete(machine); return 1; }
    virtual s32 onCompleted(ActionMachine *) { return 0; }
    virtual s32 tryCancel(ActionMachine *) { return 1; }
    virtual s32 updateBusy(ActionMachine *machine);
    virtual s32 update(ActionMachine *machine) { return updateState(machine); }
};                                      /* 0x18 */

/* Shakes the puppet for some time. */
struct Vibration : Action {
    enum Kind {
        KIND_POSITION = 0,              /* moves it a little to and fro */
        KIND_UP = 1                     /* tilts it a little to all sides */
    };

    Puppet *puppet;                     /* 0x04 */
    ActionListener *listener;           /* 0x08 */
    s32 kind;                           /* 0x0C: Kind */
    f32 timeLeft;                       /* 0x10: seconds */
    u8 pad14[0x20 - 0x14];
    simd::Vector rest;                  /* 0x20: the position or the up vector before; the puppet gets it back at the end */

    Vibration();
    void begin(s32 newKind, f32 duration);

    virtual const char *getName() { return "Vibration"; }
    virtual s32 tryStart(ActionMachine *) { return 1; }
    virtual s32 tryComplete(ActionMachine *) { return 1; }
    virtual s32 onCompleted(ActionMachine *machine) { listener->onComplete(machine); return 0; }
    virtual s32 tryCancel(ActionMachine *) { return 1; }
    virtual s32 updateBusy(ActionMachine *machine);
    virtual s32 update(ActionMachine *machine) { return updateState(machine); }
};                                      /* 0x30 */

/* Turns the puppet round and round. It does not end by itself. */
struct Spin : Action {
    enum Axis {
        AXIS_VERTICAL = 0,              /* changes the direction of the puppet */
        AXIS_FREE = 1                   /* turns the model around axis; the puppet must not place its model itself then */
    };

    Puppet *puppet;                     /* 0x04 */
    ActionListener *listener;           /* 0x08 */
    f32 angle;                          /* 0x0C: radians, between -pi and pi */
    f32 speed;                          /* 0x10: radians for each second */
    u8 pad14[0x20 - 0x14];
    EnemyMatrix base;                  /* 0x20: the rotation of the model at the beginning */
    simd::Vector offset;                /* 0x60: how far the point around which it turns is above the position of the puppet */
    simd::Vector axis;                  /* 0x70: of length 1, for AXIS_FREE; set by the owner */
    s32 axisKind;                       /* 0x80: Axis */
    bool unknown_84;                    /* false */

    Spin();
    /* newAngle: the first angle; for AXIS_VERTICAL the direction of the puppet is added. aroundMiddle: turns around a point as high
     * as the mark in the middle of the model; false: offset stays as it is. */
    void begin(s32 newAxisKind, u8 aroundMiddle, f32 newAngle, f32 newSpeed);

    virtual const char *getName() { return "Spin"; }
    virtual s32 tryStart(ActionMachine *) { return 1; }
    virtual s32 tryComplete(ActionMachine *machine) { listener->onComplete(machine); return 1; }
    virtual s32 onCompleted(ActionMachine *) { return 0; }
    virtual s32 tryCancel(ActionMachine *) { return 1; }
    virtual s32 updateIdle(ActionMachine *machine);
    virtual s32 updateBusy(ActionMachine *machine);
    virtual s32 update(ActionMachine *machine) { return updateState(machine); }
};                                      /* 0x90 */

/* Turns the puppet until it looks in a direction, also up and down. */
struct LookAt : Action {
    Puppet *puppet;                     /* 0x04 */
    ActionListener *listener;           /* 0x08 */
    f32 turnSpeed;                      /* 0x0C: radians for each second; 0: at once */
    simd::Vector direction;             /* 0x10: the level part of the direction */
    simd::Vector up;                    /* 0x20: the up vector that belongs to it */
    f32 directionLeft;                  /* 0x30: 0 as soon as the direction is reached; at first the cosine of the angle to it */
    f32 upLeft;                         /* 0x34: the same for the up vector */

    LookAt();
    void begin(const simd::Vector *towards, f32 newTurnSpeed);

    virtual const char *getName() { return "LookAt"; }
    virtual s32 tryStart(ActionMachine *) { return 1; }
    virtual s32 tryComplete(ActionMachine *) { return 1; }
    virtual s32 onCompleted(ActionMachine *machine) { listener->onComplete(machine); return 0; }
    virtual s32 tryCancel(ActionMachine *) { return 1; }
    virtual s32 updateBusy(ActionMachine *machine);
    virtual s32 update(ActionMachine *machine) { return updateState(machine); }
};                                      /* 0x40 */

/* Throws the puppet back after a hit: it slides, tilts and stands up again. */
struct Knockback : Action {
    Puppet *puppet;                     /* 0x04 */
    ActionListener *listener;           /* 0x08 */
    f32 speed;                          /* 0x0C: for each second */
    f32 deceleration;                   /* 0x10: for each second */
    u8 pad14[0x20 - 0x14];
    simd::Vector direction;             /* 0x20: where it slides to, of length 1 */
    simd::Vector tilt;                  /* 0x30: the up vector that it turns to; once it is reached, straight up */
    f32 delay;                          /* 0x40: seconds that it still lasts after the puppet has stopped */
    f32 turnSpeed;                      /* 0x44: of the up vector, radians for each second */
    f32 riseSpeed;                      /* 0x48: upwards, for each second */
    f32 riseAcceleration;               /* 0x4C: for each second; negative for something that falls */

    Knockback();
    void begin(const simd::Vector *newDirection, const simd::Vector *newTilt, f32 newSpeed, f32 newDeceleration, f32 newDelay,
               f32 newTurnSpeed, f32 newRiseSpeed, f32 newRiseAcceleration);

    virtual const char *getName() { return "Knockback"; }
    virtual s32 tryStart(ActionMachine *) { return 1; }
    virtual s32 tryComplete(ActionMachine *) { return 1; }
    virtual s32 onCompleted(ActionMachine *machine) { listener->onComplete(machine); return 0; }
    virtual s32 tryCancel(ActionMachine *) { return 1; }
    virtual s32 updateBusy(ActionMachine *machine);
    virtual s32 update(ActionMachine *machine) { return updateState(machine); }
};                                      /* 0x50 */

}

extern "C" {
/* Enters a state, or the first state of a group. The result is 0 if the tracer forbids it. */
s32 enemy_ActionMachine_enter(enemy::ActionMachine *machine, enemy::ActionState *state);
/* Sends an event to the machine: ActionEvent. The result is 0 if the state had no use for it. */
s32 enemy_ActionMachine_dispatch(enemy::ActionMachine *machine, s32 event);
}

#endif
