#ifndef GAME_PLAYER_DAMAGE_H
#define GAME_PLAYER_DAMAGE_H

/*
 * The states after a hit. The names in quotes are the original ones. A state ends with playerState_createFromInput: he stands again, or
 * does at once what the buttons ask for.
 */

#include "game/player/costume.h"

/*
 * "Die": his energy is used up, or he has fallen out of the stage. begin takes the controls away and plays the motion, then `wait` runs
 * in every frame until the stage starts again. The classes below decide what is special about it; one more is in swimming (he drowns).
 */
struct PlayerDie : PlayerState {
    PlayerState *(PlayerDie::*step)();          /* 0x2C */
    s32 cause;                                  /* 0x34: DieCause */
    const char *motion;                         /* 0x38 */
    s32 voice;                                  /* 0x3C: a VOICE_LINE, -1: none */

    PlayerDie(PlayerBody *body, s32 cause, const char *motion, s32 voice);
    virtual ~PlayerDie();
    virtual PlayerState *update() { return (this->*step)(); }
    virtual void start() {}                     /* 0x14: once, after the motion was started */
    virtual void act() {}                       /* 0x18: in every frame */

    PlayerState *begin();
    PlayerState *wait();
};                                              /* 0x40 */

/* What stageCommand_killPlayer has to know at the end of the stage: 0 the first one, 1 the other two. */
enum DieCause {
    DIE_NO_ENERGY = 0,
    DIE_FALL = 1,
    DIE_DROWN = 2                               /* in swimming */
};

#ifndef VERSION_SCPS_15096
/* The view while he lies there: only if he dies above a place where he falls deep. The Japanese version does not have it. */
struct PlayerDieCamera : CameraRequest {
    PlayerState *owner;                         /* 0x0C */
    bool active;                                /* 0x10 */

    PlayerDieCamera(PlayerState *owner) : CameraRequest(300), owner(owner), active(false) {}
    virtual void apply(void *camera);
};
#endif

/* No energy left: he is thrown up once more, falls and stays there. In water he sinks. */
struct PlayerDieNoEnergy : PlayerDie {
    s32 dizzyFrames;                            /* 0x40: until the sound of dizziness comes, with a word from him */
    s32 landFrames;                             /* 0x44: until his body hits the ground in the motion */
    bool rises;                                 /* 0x48: has not come down yet */
    u8 sinks;                                   /* 0x49 */
#ifndef VERSION_SCPS_15096
    PlayerDieCamera camera;                     /* 0x4C */
#endif

    PlayerDieNoEnergy(PlayerBody *body);
    virtual void start();
    virtual void act();
};

/* The view while he falls out of the stage. */
struct PlayerDieFallCamera : CameraRequest {
    PlayerState *owner;                         /* 0x0C */

    PlayerDieFallCamera(PlayerState *owner) : CameraRequest(300), owner(owner) {}
    virtual void apply(void *camera);
};

/* He has fallen out of the stage. */
struct PlayerDieFall : PlayerDie {
    PlayerDieFallCamera camera;                 /* 0x40 */

    PlayerDieFall(PlayerBody *body);
    virtual void start();
};                                              /* 0x50 */

/* "LightDamage": a weak hit on the ground. He is pushed back a little and stays on his feet, or down if he was lying. */
struct PlayerLightDamage : PlayerState {
    PlayerState *(PlayerLightDamage::*step)();  /* 0x2C */
    bool lying;                                 /* 0x34 */

    PlayerLightDamage(PlayerBody *body);
    virtual ~PlayerLightDamage()
    {
        PlayerBody *body = this->body;
        PlayerBody_setUntouchable(body, 1.5f);
        PlayerFace_setMood(&body->face, 1);
    }
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *recover();
};                                              /* 0x40 */

/* "HeavyDamage": a strong hit, or any hit in the air. He is thrown up and back, lands on his back or his face, lies there for a moment
 * and gets up. */
struct PlayerHeavyDamage : PlayerState {
    PlayerState *(PlayerHeavyDamage::*step)();  /* 0x2C */
    s32 lieFrames;                              /* 0x34 */
    bool fromBehind;                            /* 0x38: he falls on his face; it goes on as "PressedDamage" */
    bool weak;                                  /* 0x39: a weak hit in the air: he gets up sooner */
    f32 power;                                  /* 0x3C: of the hit; not used */
    u128 direction;                             /* 0x40: of the hit; not used */

    PlayerHeavyDamage(PlayerBody *body, const Hit &hit, bool weak);
    virtual ~PlayerHeavyDamage()
    {
        PlayerBody *body = this->body;
        PlayerBody_setUntouchable(body, 1.5f);
        PlayerFace_setMood(&body->face, 1);
    }
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *fly();
    PlayerState *land();
    PlayerState *bounce();
    PlayerState *stop();
    PlayerState *lie();
    PlayerState *getUp();
    PlayerState *recover();
};                                              /* 0x50 */

/* "ZeroDamage": a hit without power from the front, or with a costume on. It only throws him up a little. */
struct PlayerZeroDamage : PlayerState {
    PlayerState *(PlayerZeroDamage::*step)();   /* 0x2C */
    bool costumed;                              /* 0x34: he comes down on his feet and goes on */

    PlayerZeroDamage(PlayerBody *body, bool costumed);
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *fly();
    PlayerState *land();
    PlayerState *recover();
};                                              /* 0x40 */

/* Two glides that are 0 until they are started. */
struct ClearedPointTween : PointTween {
    ClearedPointTween();
};

/* "SlipDown": his feet slip away: a hit without power from behind, or something slippery under him. He falls and slides on while the ground
 * is steep. */
struct PlayerSlipDown : PlayerState {
    PlayerState *(PlayerSlipDown::*step)();     /* 0x2C */
    ClearedPointTween unknown_40;               /* 0x40: is not used here */
    bool byHit;                                 /* 0xA0 */

    PlayerSlipDown(PlayerBody *body, bool byHit);
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *fly();
    PlayerState *land();
    PlayerState *slide();
    PlayerState *stop();
    PlayerState *recover();
};                                              /* 0xB0 */

/* The view of "SpringDamage". */
struct PlayerSpringDamageCamera : CameraRequest {
    PlayerState *owner;                         /* 0x0C */

    PlayerSpringDamageCamera(PlayerState *owner) : CameraRequest(101), owner(owner) {}
    virtual void apply(void *camera);
};

/* "SpringDamage": the ground hurts (lava, hot or icy water). He stands still for a moment and jumps up by 65 units; meanwhile he can be steered. */
struct PlayerSpringDamage : PlayerState {
    PlayerState *(PlayerSpringDamage::*step)(); /* 0x2C */
    s32 waitFrames;                             /* 0x34 */
    ZeroTween height;                           /* 0x38: where he is on the way up */
    PlayerSpringDamageCamera camera;            /* 0x50 */

    PlayerSpringDamage(PlayerBody *body);
    virtual ~PlayerSpringDamage()
    {
        PlayerBody *body = this->body;
        PlayerBody_setUntouchable(body, 1.5f);
    }
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *wait();
    PlayerState *jump();
    PlayerState *fly();
};                                              /* 0x60 */

/* "Holding": an enemy holds him. Shaking the sticks frees him: each change of a stick counts (StickInput::leftChanged, rightChanged). */
struct PlayerHolding : PlayerState {
    PlayerState *(PlayerHolding::*step)();      /* 0x2C */
    s32 needed;                                 /* 0x34: he is free after so many, 0: only the enemy can let go */
    s32 shakes;                                 /* 0x38: so many until now, */
    f32 passed;                                 /* 0x3C: and half a one for each frame */
    s32 kind;                                   /* 0x40: 0: he stays in the air, 1: he falls, 2: the same with an effect */
    f32 speed;                                  /* 0x44: he struggles faster while he shakes them */

    PlayerHolding(PlayerBody *body, s32 kind, s32 needed);
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *struggle();
};                                              /* 0x50 */

/* "PressedDamage": he lies flat on his face: after a fall of 200 units or more, or thrown down by a hit from behind. */
struct PlayerPressedDamage : PlayerState {
    PlayerState *(PlayerPressedDamage::*step)();    /* 0x2C */
    u8 fromHigh;                                /* 0x34: a deep fall: louder, and the picture shakes more */
    s32 lieFrames;                              /* 0x38 */

    PlayerPressedDamage(PlayerBody *body, u8 fromHigh, s32 lieFrames);
    virtual ~PlayerPressedDamage()
    {
        PlayerBody *body = this->body;
        PlayerBody_setUntouchable(body, 1.5f);
    }
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *lie();
    PlayerState *getUp();
    PlayerState *recover();
};                                              /* 0x40 */

extern "C" {
s32 PlayerBody_canBeHit(PlayerBody *self, Entity *source);
s32 PlayerBody_takeHit(PlayerBody *self, Entity *source, const Hit *hit);
u128 PlayerBody_getHitDirection(PlayerBody *self);                      /* horizontal, from him to what hit him */
PlayerState *PlayerCostumeState_reactToHit(PlayerCostumeState *self);
PlayerState *PlayerCostumeState_takeEnergy(PlayerState *self, f32 power);

PlayerState *PlayerLightDamage_create(PlayerBody *body);
PlayerState *PlayerHeavyDamage_create(PlayerBody *body, const Hit &hit, bool weak);
PlayerState *PlayerSlipDown_create(PlayerBody *body, bool byHit);
PlayerState *PlayerSpringDamage_create(PlayerBody *body);
PlayerState *PlayerHolding_create(PlayerBody *body, s32 kind, s32 needed);
PlayerState *PlayerPressedDamage_create(PlayerBody *body, u8 fromHigh, s32 lieFrames);
PlayerState *PlayerDieNoEnergy_create(PlayerBody *body);
PlayerState *PlayerDieFall_create(PlayerBody *body);
}

#endif
