#ifndef GAME_PLAYER_STATES_H
#define GAME_PLAYER_STATES_H

/*
 * PlayerState: what the player does at the moment. The names of the states are the original ones: each state has its own as a
 * text ("Stand", "Jump", "Swimming").
 *
 * States lie inside each other, three deep:
 *
 *     TopState            always there
 *       "Costume"         the class of the costume that he wears; it decides what the buttons do
 *         the action      "Stand", "Running", "Jump", "NetStanding", ...
 *           a swing       some actions carry the swing of a gadget with them
 *
 * An update begins at the innermost state. It answers with the state that comes after it, or 0 to go on. The state around it
 * deletes the old one, takes the new one and updates it at once, so an action can begin and pass on in the same frame
 * (PlayerState_changeTo). A new costume is not for the state "Costume" but for the one around it: wantsTop.
 *
 * Most states are written in steps: step points to the method for this frame. The first one, called begin, sets the motion, the
 * action number and the flags in PlayerBody, puts the next method into step and calls it.
 */

#include "game/player/player_body.h"

struct PlayerState;

extern "C" {
/* Functions of the class (original file player/attack). */
void PlayerState_deleteInner(PlayerState *self);
void PlayerState_setInner(PlayerState *self, PlayerState *inner);
void PlayerState_preDrawAll(PlayerState *self);
void PlayerState_interactAll(PlayerState *self);
PlayerState *PlayerState_updateAll(PlayerState *self);
PlayerState *PlayerState_changeTo(PlayerState *self, PlayerState *next); /* what the state around it has to take instead */
}

struct PlayerState {
    u128 name;                  /* 0x10 */
    PlayerBody *body;           /* 0x20 */
    PlayerState *inner;         /* 0x24 */
    u8 isTop;                   /* 0x28: only TopState */
    u8 wantsTop;                /* 0x29: a costume: belongs into the TopState */
    u8 innerChanged;            /* 0x2A: inner is another one than before */

    PlayerState(u128 name, PlayerBody *body) : name(name), body(body), inner(0), isTop(false), wantsTop(false), innerChanged(false) {}
    PlayerState(u128 name, PlayerBody *body, bool wantsTop)
        : name(name), body(body), inner(0), isTop(false), wantsTop(wantsTop), innerChanged(false) {}

    virtual ~PlayerState() { PlayerState_deleteInner(this); }   /* 0x00, 0x04 */
    virtual void preDraw() {}                                   /* 0x08 */
    virtual void interact() {}                                  /* 0x0C */
    virtual PlayerState *update() { return 0; }                 /* 0x10: the state that comes next, or 0 */
};

/* matching device: an object whose destructor does nothing. Because of it the last call of a function stays a call. */
struct Frame {
    ~Frame() {}
};

/* A view of its own while a state lasts: an entry in the list of the camera, which uses the one with the highest priority.
 * (Its functions: 0x00321378 to 0x00321564.) */
struct CameraRequest {
    const char *name;
    s32 priority;

    CameraRequest(s32 priority);

    virtual void virtual_00();
    virtual void virtual_04();
    virtual void virtual_08();
    virtual void virtual_0C();
    virtual ~CameraRequest();                                   /* 0x10, 0x14 */
    virtual void apply(void *camera) = 0;                       /* 0x18: writes distance, height and angle into the camera */
};

/* The state "TopState": puts the costume on and stays. */
struct PlayerTopState : PlayerState {
    PlayerState *(PlayerTopState::*step)();     /* 0x2C */

    PlayerTopState(PlayerBody *body);

    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *stay();
    void putOnCostume();
};

/* The view while the player flies around with DebugMove. */
struct PlayerDebugCamera : CameraRequest {
    PlayerState *owner;                         /* 0x0C */

    PlayerDebugCamera(PlayerState *owner) : CameraRequest(300), owner(owner) {}
    virtual void apply(void *camera);
};

/* The state "DebugMove": the developers' way to fly through a stage. */
struct PlayerDebugMove : PlayerState {
    PlayerState *(PlayerDebugMove::*step)();    /* 0x2C */
    PlayerDebugCamera camera;                   /* 0x34 */

    PlayerDebugMove(PlayerBody *body);

    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *fly();
    void fillUp();
};

/* What a state asks playerState_createFromInput for. */
enum StateRequestFlag {
    REQUEST_REST_AT_END = 0x01, /* the resting state when the motion is over */
    REQUEST_REST = 0x02,        /* the resting state in any case */
    REQUEST_MOVE = 0x04,        /* running or crawling with the left stick */
    REQUEST_AIM = 0x08,         /* the resting state when the right stick is used, so that he can swing */
    REQUEST_JUMP = 0x10,
    REQUEST_LIE = 0x20,         /* lying down with L3 */
    REQUEST_LIE_AGAIN = 0x40    /* if the resting state is LieDown: without the motion of getting there */
};

struct StateRequest {
    s32 flags;                  /* StateRequestFlag */
    f32 frame;                  /* from this frame of the motion on; -1: at any time */
    s32 blendFrames;            /* for the change to the next motion */

    StateRequest() {}
    StateRequest(s32 flags, f32 frame, s32 blendFrames) : flags(flags), frame(frame), blendFrames(blendFrames) {}
};

extern "C" {
/* Makers of states. blendFrames: how long the new motion is blended with the one before. */
PlayerState *playerState_createResting(PlayerBody *body, s32 blendFrames, bool lieAgain);
PlayerState *playerState_createFromInput(PlayerBody *body, const StateRequest &request);
PlayerState *playerState_createHolding(PlayerBody *body);
PlayerState *PlayerDebugMove_create(PlayerBody *body);
PlayerState *PlayerStand_create(PlayerBody *body, s32 blendFrames);          /* "Stand" */
PlayerState *PlayerRunning_create(PlayerBody *body, s32 blendFrames);          /* "Running" */
PlayerState *PlayerLieDown_create(PlayerBody *body, bool again);               /* "LieDown" */
PlayerState *PlayerJump_create(PlayerBody *body, PlayerAir air, f32 crouchPart, f32 power);  /* "Jump" */
PlayerState *PlayerFall_create(PlayerBody *body, bool playsMotion, f32 slowDown, f32 speed); /* "Fall" */
}

#endif
