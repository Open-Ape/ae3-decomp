#ifndef GAME_PLAYER_DRESS_H
#define GAME_PLAYER_DRESS_H

/*
 * How the player puts a costume on and takes it off.
 *
 *   Dress        gathers, leaps and stops in the air; the menu with the costumes opens; light and sound while the files are
 *                loaded; then the energy is paid and startCostume makes the new costume
 *   DressFall    the first action in the new costume: the player comes down, lands and strikes a pose
 *   Undress      back to the normal clothes
 *   MonkeyBuster what a costume throws to catch a monkey
 *
 * The four names are the original ones.
 */

#include "game/gadgets/camera.h"
#include "game/player/costume_base.h"
#include "game/player/matrix.h"
#include "random_range.h"
#include "voice_line.h"

struct Dress;
struct DressFall;

/* Brings the camera to a fixed place while the costume is chosen. */
struct DressCamera : CameraHook {
    Dress *action;                  /* 0x0C */

    DressCamera(s32 place) : CameraHook(place) {}
    virtual ~DressCamera() {}
    virtual void aim(FollowCamera *camera);
};

struct Dress : PlayerState {
    PlayerState *(Dress::*step)();  /* 0x2C */
    s32 result;                     /* 0x34: DressResult; nothing is known to read it */
    s32 kind;                       /* 0x38: PlayerCostumeKind that was chosen */
    u8 unknown_3C[4];
    u128 velocity;                  /* 0x40: along the ground, before the change */
    Tween lift;                     /* 0x50: how high the player has risen; later the way down */
    s32 updatesToMenu;              /* 0x68: counts down; then the menu opens */
    s32 unknown_6C;
    bool loading;                   /* 0x70: files are being loaded */
    bool menuOpened;                /* 0x71 */
    bool unknown_72;
    u8 hasEnergy;                   /* 0x73 */
#ifndef VERSION_SCPS_15096
    u8 quick;                       /* 0x74: the quick change */
#endif
    EffectHandle glow;              /* 0x76 (Japanese version: 0x74): the light during the leap */
    EffectHandle unknown_7A;
    DressCamera camera;             /* 0x80 (0x7C) */

    Dress(PlayerBody *player);
    virtual ~Dress();
    virtual void preDraw();
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *gather();
    PlayerState *leap();
    PlayerState *hang();
    PlayerState *choose();
    PlayerState *change();
    PlayerState *finish();
    PlayerState *giveUp();
    PlayerState *fall();
    bool rise();
};                                  /* 0x90 */

enum DressResult {
    DRESS_GOES_ON = 0,
    DRESS_NO_ENERGY = 1,
    DRESS_NOTHING_CHOSEN = 2
};

struct DressFallCamera : CameraHook {
    DressFall *action;              /* 0x0C */

    DressFallCamera(s32 place) : CameraHook(place) {}
    virtual ~DressFallCamera() {}
    virtual void aim(FollowCamera *camera);
};

struct DressFall : PlayerState {
    PlayerState *(DressFall::*step)();  /* 0x2C */
    bool spoken;                        /* 0x34: the voice has said the name of the costume, probably */
    bool turned;                        /* 0x35: to the camera, for the pose */
    bool nearGround;                    /* 0x36: the change was at most 30 units above the ground */
    f32 phase;                          /* 0x38: 0 to 3: how many of the effects of the fall have been */
    Tween speed;                        /* 0x3C: the player falls with the third power of it */
    DressFallCamera camera;             /* 0x54 */

    DressFall(PlayerBody *player) __attribute__((always_inline));
    virtual ~DressFall();
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *fall();
    PlayerState *land();
    PlayerState *pose();
};                                  /* 0x70 */

struct Undress : PlayerState {
    PlayerState *(Undress::*step)();     /* 0x2C */

    Undress(PlayerBody *player);
    virtual ~Undress() {}
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *finish();
};                                  /* 0x40 */

struct MonkeyBuster : PlayerState {
    Costume *costume;                       /* 0x2C */
    PlayerState *(MonkeyBuster::*step)();   /* 0x30 */
    const char *motion;                     /* 0x38 */
    const char *motionAfter;                /* 0x3C: after the throw; 0: the first one goes on */
    u8 thrown;                              /* 0x40 */
    u8 inAir;                               /* 0x41 */
    s32 kind;                               /* 0x44: what is thrown, probably */
    f32 size;                               /* 0x48 */

    MonkeyBuster(Costume *costume, const char *motion, const char *after, s32 kind, f32 size);
    virtual ~MonkeyBuster();
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *throwIt();
};                                  /* 0x50 */

#endif
