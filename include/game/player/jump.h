#ifndef GAME_PLAYER_JUMP_H
#define GAME_PLAYER_JUMP_H

/*
 * The states in which the player leaves the ground: "Jump", "Fall", "HipDrop" and "Somersault". How the speed changes in the air
 * is the same for all of them: PlayerBody_moveInAir.
 */

#include "game/player/costume.h"

/* "Jump": bends the knees, takes off, flies. The second jump in the air is the same state. */
struct PlayerJump : PlayerState {
    PlayerState *(PlayerJump::*step)();         /* 0x2C */
    s32 crouchFrames;                           /* 0x34: until he takes off */
    f32 crouchPart;                             /* 0x38: how much of the usual time he bends the knees, 0.0: he takes off at once */
    f32 power;                                  /* 0x3C: speed upwards, 0.0: the one of the settings */
    bool puffDone;                              /* 0x40: the puff of air under his feet in the second jump */
    PlayerAir air;                              /* 0x44: AIR_JUMP, or AIR_SECOND_JUMP: begins with the second one */

    PlayerJump(PlayerBody *body, PlayerAir air, f32 crouchPart, f32 power);

    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *crouch();
    PlayerState *takeOff();
    PlayerState *fly();
    PlayerState *jumpAgain();
    PlayerState *flyAgain();
    PlayerState *moveInAir();
};                                              /* 0x50 */

/* "Fall": over an edge, after a hit, out of a ride. */
struct PlayerFall : PlayerState {
    PlayerState *(PlayerFall::*step)();         /* 0x2C */
    f32 slowDown;                               /* 0x34: what is left of the speed along the ground */
    f32 speed;                                  /* 0x38: speed upwards at the start */
    bool swaysArms;                             /* 0x3C: the motion runs slowly and from another frame each time */

    PlayerFall(PlayerBody *body, bool swaysArms, f32 slowDown, f32 speed);

    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *fall();
};                                              /* 0x40 */

/* A ball that hits what it touches (GadgetHit_construct_base). */
struct HitSphere {
    u128 center;
    f32 radius;
};

/* "HipDrop": turns over in the air and drops on what is below him. With the club or the net in his hand he also swings that. */
struct PlayerHipDrop : PlayerState {
    PlayerState *(PlayerHipDrop::*step)();      /* 0x2C */
    s64 hitNumber;                              /* 0x38: the same for all hits of one drop, so that each object is hit once */
    HitSphere sphere;                           /* 0x40: around his feet, on the way down */
    s32 frames;                                 /* 0x60: until the next step */
    s32 soundFrames;                            /* 0x64: until the next sound of the swing */
    f32 spinSpeed;                              /* 0x68: radians per second */
    bool withClub;                              /* 0x6C: the state inside this one is the swing of the club, */
    bool withNet;                               /* 0x6D: or the one of the net */

    PlayerHipDrop(PlayerBody *body);
    virtual ~PlayerHipDrop();
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *spin();
    PlayerState *startDrop();
    PlayerState *drop();
    PlayerState *hitGround();
    PlayerState *getUp();
    PlayerState *checkGadget();
};                                              /* 0x70 */

/* "Somersault": out of crawling, a roll forward and a low jump. */
struct PlayerSomersault : PlayerState {
    PlayerState *(PlayerSomersault::*step)();   /* 0x2C */
    s64 hitNumber;                              /* 0x38 */
    f32 riseSpeed;                              /* 0x40 */
    bool withClub;                              /* 0x44 */
    bool withNet;                               /* 0x45 */
    bool hasTarget;                             /* 0x46: there was a monkey in front of the net */

    PlayerSomersault(PlayerBody *body);

    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *crouch();
    PlayerState *leap();
    PlayerState *fly();
    PlayerState *getUp();
    PlayerState *checkGadget();
};                                              /* 0x50 */

/* How a monkey is caught by a net that swings during another motion (NetCatch_create). */
enum {
    CATCH_IN_SOMERSAULT = 16,
    CATCH_IN_HIP_DROP = 17
};

/* When the club hits during a swing that belongs to another motion. */
struct ClubReach {
    f32 from, to;                               /* frames of the motion */
    s32 kinds;                                  /* what it hits: bits by EntityKind, -1: everything */
    f32 radius;
    f32 damage;
};

/* Where the net looks for monkeys: a cone in front of the player. */
struct NetReach {
    u128 offset;                                /* its tip */
    u128 direction;
    s32 kinds;
    f32 range;
    f32 angle;                                  /* to each side, radians */
    f32 height;                                 /* up and down */
};

extern "C" {
void PlayerBody_land(PlayerBody *body);
s32 PlayerBody_wantsJump(PlayerBody *body);
s32 PlayerBody_wantsHipDrop(PlayerBody *body);
void PlayerBody_playLanding(PlayerBody *body);
PlayerState *playerState_createLanded(PlayerBody *body);
PlayerState *playerState_createAfterLanding(PlayerState *state);
PlayerState *PlayerJump_createSecond(PlayerBody *body);
PlayerState *PlayerHipDrop_create(PlayerBody *body);
PlayerState *PlayerSomersault_create(PlayerBody *body);

/* The swings of the gadgets as states inside of another one. */
PlayerState *ClubAttack_create(PlayerBody *body, const ClubReach *reach);
PlayerState *NetCatch_create(PlayerBody *body, const NetReach *reach, s32 wanted, s32 kind, s32 frames, s32, s32);
}

#endif
