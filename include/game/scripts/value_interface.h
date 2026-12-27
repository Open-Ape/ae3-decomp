#ifndef GAME_SCRIPTS_VALUE_INTERFACE_H
#define GAME_SCRIPTS_VALUE_INTERFACE_H

#include "game/types.h"

/*
 * A value that a script can move: the angle of a wheel, the brightness of a light, the speed of a platform. An object that has
 * one gives it away as its part "ValueIfc" (ControllerEntity, LightHandlerEntity); others keep one for themselves
 * (HeroSwitchEntity, TutoControllerEntity, the dash ball).
 *
 * The script moves it with c_ctrl("value", { entity_name = ..., func_name = ..., argv0 = ..., argv1 = ... }). The names of
 * the methods reqImm, reqDst, reqVelocity, reqLim, reqLoop, addSpring, addEvent and watchRoller are the original ones: they
 * are what a script writes for func_name.
 *
 * The value is a vector of four numbers. Scripts use only x.
 */

/* When an event of a value happens. The script writes it as flg_invoke = "+1-2...": digits are these numbers. */
enum ValueEventMoment {
    VALUE_LEAVES_ZERO = 1,
    VALUE_BECOMES_ZERO = 2,
    VALUE_REACHES_HIGHEST = 3,      /* the upper value of reqLim; it is 1 if the script has not set it */
    VALUE_LEAVES_HIGHEST = 4,
    VALUE_RISES_TO_LEVEL = 5,       /* passes the level (at_when) on its way up */
    VALUE_FALLS_BELOW_LEVEL = 6
};

/* Something that happens when the value gets somewhere: addEvent. 0x80 bytes. */
struct ValueEvent {
    simd::Octaword name;            /* 0x00: event_name; "kickEffect" also starts an effect */
    f32 level;                      /* 0x20: at_when */
    simd::Octaword entity;          /* 0x30: target_entity_name: its trigger is switched on, the effect starts at its place */
    simd::Octaword effect;          /* 0x50: effect_name */
    u8 moments;                     /* 0x70: flg_invoke: bit n - 1 stands for the ValueEventMoment n */

    s32 happensAt(s32 moment);
    void fire();
};

/* A weight on a spring that pulls the value (spring_param in the scripts). Its functions are among those of the lights,
 * around 0x0037AE24. 0xA0 bytes. */
struct ValueSpring {
    simd::Octaword name;            /* 0x00 */
    f32 friction;                   /* 0x20: what is left of the velocity after each field */
    f32 stiffness;                  /* 0x24: k_ratio */
    u8 settings28[0x50 - 0x28];     /* pos and dst_pos of the script */
    u8 hasGround;                   /* 0x50: bGround: jumps off at y = 0 */
    simd::Vector acceleration;      /* 0x60 */
    simd::Vector velocity;          /* 0x70 */
    simd::Vector rest;              /* 0x80: where it comes to rest */
    simd::Vector position;          /* 0x90 */
};

struct ValueInterface {
    enum { MOST_EVENTS = 20 };      /* nothing checks it */

    ValueEvent *events[MOST_EVENTS]; /* 0x00: its own, deleted with it */
    s32 eventCount;                 /* 0x50 */
    simd::Vector target;            /* 0x60 */
    simd::Vector velocity;          /* 0x70: change in one second */
    simd::Vector value;             /* 0x80 */
    simd::Vector lowest;            /* 0x90: for reqLim */
    simd::Vector highest;           /* 0xA0 */
    simd::Vector period;            /* 0xB0: for reqLoop */
    simd::Octaword roller;          /* 0xC0: the roller handle whose turning is the value, or empty */
    bool hasTarget;                 /* 0xE0: stops at the target */
    bool isAngle;                   /* 0xE1: stays between -pi and pi */
    bool isLimited;                 /* 0xE2 */
    bool isLooped;                  /* 0xE3 */
    ValueSpring *spring;            /* 0xE4: its own, or 0. It then sets the value in place of the velocity */

    explicit ValueInterface(simd::Vector start);
    explicit ValueInterface(f32 start);
    ~ValueInterface();

    /* One field: moves the value and fires the events for the change of x. */
    void update();

    /* The value at once. */
    void reqImm(simd::Vector value);
    /* To the target in this time (seconds), with a constant velocity. */
    void reqDst(simd::Vector target, f32 time);
    void reqDst(f32 target, f32 time);
    /* Change in one second; the spring gets it if there is one. */
    void reqVelocity(simd::Vector velocity);
    void reqVelocity(f32 velocity);
    /* The value stays between the two from now on. */
    void reqLim(simd::Vector lowest, simd::Vector highest);
    void reqLim(f32 lowest, f32 highest);
    /* The value starts at 0 again behind the period, and the other way round. */
    void reqLoop(simd::Vector period);
    void addSpring(ValueSpring *spring);
    void addEvent(const simd::Octaword &name, const simd::Octaword &entity, const simd::Octaword &effect, u8 moments, f32 level);
    void watchRoller(simd::Octaword roller);

    void keepAsAngle();
    void dropTarget();              /* goes on with its velocity */
    bool hasArrived();              /* the target is less than 0.00001 away */

    /* For debugging; empty in the finished game. */
    void print(const char *label);
    void drawDebug();

private:
    void reset();                   /* everything but the value and the events */
    void clearEvents();             /* there are none yet */
    void deleteEvents();
    void limit();
    void loop();
    void followRoller();
    void fireEvents(f32 before, f32 now);
};

/* sizeof is 0xF0. */

extern "C" {
/* Whether a script may write this name for func_name. Nobody asks. */
bool valueInterface_isCommand(const simd::Octaword *name);
}

#endif
