#ifndef GAME_PLAYER_GROUND_H
#define GAME_PLAYER_GROUND_H

/*
 * The states in which the player is on the ground and has nothing special to do: "Stand", "Running" (also sneaking) and "LieDown"
 * (lying, crawling, hiding), and the two with which a stage begins and ends: "Warpin" and "Clear".
 */

#include "game/player/costume.h"
#include "game/player/camera_numbers.h"

/* "Stand". After some seconds without a button he begins to play around ("idl_s_01"). */
struct PlayerStand : PlayerState {
    PlayerState *(PlayerStand::*step)();        /* 0x2C */
    s32 blendFrames;                            /* 0x34 */
    f32 idleTime;                               /* 0x38: he begins when PlayerBody::noInputTime has reached this */
    bool idles;                                 /* 0x3C */

    PlayerStand(PlayerBody *body, s32 blendFrames);
    virtual ~PlayerStand() { Costume_showWeapon(body->costume, true); }
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *stand();
};                                              /* 0x40 */

/* The vector with another y. An argument by reference keeps the compiler from ending the function with a jump. */
static inline u128 withHeight(const u128 &v, f32 y) { return withY(v, y); }

/*
 * "Running". With the stick pushed less than 0.98 he sneaks. Otherwise he starts with the motion "run_?_start" and goes on with
 * "run_?". The hero runs faster and faster: each 28 frames he gets a push.
 */
struct PlayerRunning : PlayerState {
    PlayerState *(PlayerRunning::*step)();      /* 0x2C */
    s32 blendFrames;                            /* 0x34 */
    f32 accel;                                  /* 0x38: units per second, in each frame */
    f32 speed;                                  /* 0x3C: the most, units per second */
    f32 turning;                                /* 0x40: 0.0 to 1.0: how much the stick has turned lately; from 0.5 on he brakes */
    f32 lastStepFrame;                          /* 0x44: the frame of the motion in which a foot made its last sound */
    f32 pushSpeed;                              /* 0x48: the push of the hero, on top of speed */
    s32 pushFrames;                             /* 0x4C: until the push */

    PlayerRunning(PlayerBody *body, s32 blendFrames);
    /* The pivot of the model goes back to the middle of his feet. */
    virtual ~PlayerRunning() { body->mover.pivot = withHeight((u128)0, getY(body->mover.pivot)); }
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *startSneaking();
    PlayerState *sneak();
    PlayerState *startRunning();
    PlayerState *speedUp();
    PlayerState *startFullRun();
    PlayerState *run();
    f32 getSpeed();
    f32 getAccel();
    void brakeOnTurns(PlayerBody *body);
    PlayerState *move();
    void makeSteps(PlayerBody *body);
};                                              /* 0x50 */

/* The view while he lies: nearer, and lower. */
struct PlayerLieDownCamera : CameraRequest {
    PlayerBody *body;                           /* 0x0C */

    PlayerLieDownCamera(PlayerBody *body) : CameraRequest(101), body(body) {}
    virtual void apply(void *camera);
};

/* "LieDown": lies, crawls with the left stick, hides under his arms with R3, does a somersault with the jump button. */
struct PlayerLieDown : PlayerState {
    PlayerState *(PlayerLieDown::*step)();      /* 0x2C */
    bool again;                                 /* 0x34: he was lying already: without the motion of getting down */
    bool landed;                                /* 0x35: the sound was made */
    s32 blendFrames;                            /* 0x38 */
    f32 hideTime;                               /* 0x3C: seconds */
    s32 noGadgetFrames;                         /* 0x40: until he can use his gadget */
    s32 getUpFrames;                            /* 0x44 */
    PlayerLieDownCamera *camera;                /* 0x48 */

    PlayerLieDown(PlayerBody *body, bool again);
    virtual ~PlayerLieDown()
    {
        PlayerBody *body = this->body;
        body->lying = false;
        PlayerBody_holdChain(body, 0, false);
        PlayerBody_showGadget(body);
        delete camera;
    }
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *startDropping();
    PlayerState *drop();
    PlayerState *startLying();
    PlayerState *lie();
    PlayerState *startGettingUp();
    PlayerState *getUp();
    PlayerState *startCrawling();
    PlayerState *crawl();
    PlayerState *checkInput();
    PlayerState *startHiding();
    PlayerState *hide();
};                                              /* 0x50 */

/* The view of "Warpin": high up and far away. */
struct PlayerWarpinCamera : CameraRequest {
    PlayerState *owner;                         /* 0x0C */

    PlayerWarpinCamera(PlayerState *owner) : CameraRequest(300), owner(owner) {}
    virtual void apply(void *camera);
};

/* "Warpin": comes into a stage out of a column of light: four things happen one after the other. */
struct PlayerWarpin : PlayerState {
    PlayerState *(PlayerWarpin::*step)();       /* 0x2C */
    f32 time;                                   /* 0x34: what the maker was told; not used */
    s32 flashFrames;                            /* 0x38: until the picture flashes, */
    s32 lightFrames;                            /* 0x3C: until the light comes down, */
    s32 appearFrames;                           /* 0x40: until he is there, */
    s32 dropFrames;                             /* 0x44: and until he falls to the ground */
    PlayerWarpinCamera camera;                  /* 0x48 */

    PlayerWarpin(PlayerBody *body, f32 time);
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *appear();
};                                              /* 0x60 */

struct PlayerClear;

/* The view of "Clear". */
struct PlayerClearCamera : CameraRequest {
    PlayerClear *owner;                         /* 0x0C */

    PlayerClearCamera(PlayerClear *owner) : CameraRequest(300), owner(owner) {}
    virtual void apply(void *camera);
};

/*
 * "Clear": the end of a stage. He comes down to the ground while the camera moves in, is put on the place for the pose (if the stage
 * has one), poses and is warped away.
 */
struct PlayerClear : PlayerState {
    PlayerState *(PlayerClear::*step)();        /* 0x2C */
    ZeroTween distance;                         /* 0x34: of the camera */
    ZeroTween turn;                               /* 0x4C: of the camera, radians */
    bool rises;                                 /* 0x64: the pose is over, the warp has begun */
    u8 falls;                                   /* 0x65: he was in the air when the stage was done */
    f32 unknown_68;                             /* 0x68: a number of the camera, 50 */
#ifdef VERSION_SCPS_15096
    s32 smileFrame;                             /* 0x6C: this version counts frames */
    s32 frame;                                  /* 0x70 */
    bool musicStarted;                          /* 0x74: "Clear" plays */
#else
    bool musicStarted;                          /* 0x6C: "Clear" plays */
    f32 time;                                   /* 0x70: seconds since the pose began */
    s32 smileFrames;                            /* 0x74: until his face changes */
    s32 sparkFrames;                            /* 0x78: until the next sparks */
    s32 stage;                                  /* 0x7C: what has happened of the warp: 0 to 3 */
#endif
    PlayerClearCamera camera;                   /* 0x80, in the Japanese version 0x78 */

    PlayerClear(PlayerBody *body);
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *land();
    PlayerState *startPose();
    PlayerState *pose();
};

/* When the feet touch the ground in a motion: for each part of it the foot in front, and the frame of the sound. */
struct StepPart {
    s32 foot;
    f32 until;                                  /* the last frame of this part, -1: the end of the motion */
    f32 sound;                                  /* -1: none */
};

struct StepTable {
    s32 count;
    StepPart parts[6];
    f32 startFrame[2];                          /* where the motion begins, by the foot that is in front */
};                                              /* 0x54 */

enum StepMotion {
    STEPS_SNEAK,
    STEPS_START,
    STEPS_RUN,
    STEPS_COUNT
};

/* How he goes with the stick as it is: he runs only while it is pushed nearly all the way. */
enum Gait {
    GAIT_SNEAK = 0,
    GAIT_RUN = 2
};

static inline s32 gaitOf(PlayerBody *body)
{
    return PlayerBody_getLeftLength(body) >= 0.98f ? GAIT_RUN : GAIT_SNEAK;
}

extern "C" {
extern const StepTable D_00710190[2][STEPS_COUNT];      /* by PlayerCharacter and StepMotion */
PlayerLieDownCamera *PlayerLieDownCamera_create(PlayerBody *body);
PlayerState *PlayerWarpin_create(PlayerBody *body, f32 time);
PlayerState *PlayerClear_create(PlayerBody *body);
}

#endif
