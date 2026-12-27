#ifndef GAME_BOSSES_GOLIAC_H
#define GAME_BOSSES_GOLIAC_H

/*
 * Goliac, the first of the two fights against the large robot (stage sp1_b): Specter sits in its head. The head turns to the
 * player and shoots; two keys on its sides wind it up. When both keys are knocked in, the cockpit opens; a hit there makes
 * Specter flee, and the player leaves the robot in the flying turtle. docs/game/bosses.md describes the fight.
 */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/goliac_parts.h"
#include "game/bosses/manager.h"

/* A picture that is being drawn: size, place and direction of the eye, angle. */
struct I3dRender;

/*
 * A view into the scene from an object: something that sets up a render for a picture of its own. Who asks for it is not known;
 * the view follows the player and becomes narrower when the head has found them, like the light of the eyes.
 */
struct boss_ViewSource {
    virtual bool isViewOn() = 0;                    /* 0x00 */
    virtual u128 getViewPosition() = 0;             /* 0x04 */
    virtual bool setView(I3dRender *render) = 0;    /* 0x08 */
    virtual bool getViewSize(s32 *size) = 0;        /* 0x0C: width and height in pixels */
    virtual void virtual_10() {}                    /* 0x10 */
};

/* b_GoliacParam.exdb: the first row for the first fight, the second for a fight again. */
struct boss_GoliacParam {
    Octaword name;
    f32 cannoninterval;     /* 0x20 */
    f32 cannonrotSpeed;     /* 0x24 */
    f32 findRadius1;        /* 0x28 */
    f32 lasercollRadius;    /* 0x2C */
    f32 lasertraceRate;     /* 0x30 */
    f32 lasertraceRate0;    /* 0x34 */
    f32 maxStopTime;        /* 0x38 */
    f32 normalTrace0;       /* 0x3C */
    f32 normalTrace1;       /* 0x40 */
    f32 shotWait;           /* 0x44 */
    f32 weakOpenTime;       /* 0x48 */
    f32 weakrotSpeed;       /* 0x4C */
};

/* States of the head. The comments give the names in the game. */
enum boss_GoliacHeadState {
    GOLIAC_HEAD_IDLE = 0,       /* "in preparation" */
    GOLIAC_HEAD_DEMO = 1,       /* "demo in the middle": the cockpit was hit, Specter flees */
    GOLIAC_HEAD_DEMO2 = 2,      /* "demo in the middle 2": both keys are in, the cockpit opens */
    GOLIAC_HEAD_FOUND = 3,      /* "has found": follows the player and shoots; it begins with this */
    GOLIAC_HEAD_LASER = 4,      /* "laser": nothing is left of it but the name */
    GOLIAC_HEAD_STOPPED = 5,    /* "out of action": hits have stopped it for stopTime */
    GOLIAC_HEAD_WEAK = 6        /* "weak point unfolded": the cockpit is open and can be hit */
};

struct boss_Weak;
struct boss_Cannon;
struct boss_FTDEMO;

/* The head of Goliac with Specter in it; boss_ManagerGoliac_create makes it. It stands in the origin of the world. */
struct boss_GoliacHead : boss_bossBase, boss_ViewSource {
    s32 unknown_128;
    f32 viewAngle;          /* 0x12C: degrees; 5 to 35, "zoom" in the debug menu */
    u128 viewFrom;          /* 0x130: a point in front of the head */
    u128 viewTarget;        /* 0x140: follows the player, slowed down */
    u8 pad150[0x160 - 0x150];
    f32 unknown_160[4];     /* 0x160: "place Z" in the debug menu */
    f32 stopTime;           /* 0x170: seconds that the head stands still; each hit adds some */
    boss_PaletteFade eyes;  /* 0x174 */
    bool looks;             /* 0x1B4: true from the first update on */
    bool seesPlayer;        /* 0x1B5: the line from viewFrom to viewTarget meets the player; not used */
    bool isPlayerNear;      /* 0x1B6: the player is within findRadius of viewTarget and no wall is before it: the head shoots */
    bool hasShot;           /* 0x1B7 */
    boss_Weak *left;        /* 0x1B8: the key on the left side */
    boss_Weak *right;       /* 0x1BC */
    boss_FTDEMO *turtle;    /* 0x1C0: in state GOLIAC_HEAD_DEMO */
    boss_Cannon *cannon[2]; /* 0x1C4 */
    boss_Puppet *specter;   /* 0x1CC */
    boss_Puppet *chair;     /* 0x1D0: he sits on it */
    SceneryModel *shape;    /* 0x1D4: sp1_b_head, a part of the scene that moves with the head */
    boss_Util_MotionCamera *camera; /* 0x1D8 */
    boss_DemoEvent event;   /* 0x1E0 */
    f32 maxStopTime;        /* 0x240: from the table; not used */
    f32 weakOpenTime;       /* 0x244: from the table; not used */
    f32 turnSpeed;          /* 0x248: to the player, radians per second; column normalTrace0 */
    f32 turnShare;          /* 0x24C: the part of the rest of the way that it turns besides in each frame; column normalTrace1 */
    f32 shotWait;           /* 0x250: twice the seconds between two shots, because reload runs down twice as fast */
    f32 findRadius;         /* 0x254: units */
    boss_Effect stopSmoke[3];   /* 0x260: stopped by hits */
    boss_Effect thinSmoke[3];   /* 0x500: another smoke at the same points, not started here */
    boss_Effect bodyHit;        /* 0x7A0 */
    boss_Effect headHit;        /* 0x880 */
    boss_Effect explosions;     /* 0x960: at random places before the turtle comes */
    boss_Effect burner;         /* 0xA40: below the head while it flies away */
    boss_Effect burnerSmoke;    /* 0xB20 */
    boss_Sound cockpitHit;      /* 0xC00: gol_b_cokpit_damage */
    boss_Sound keyHit;          /* 0xC80: gol_b_weak_damage; when the head runs again */
    boss_Sound voiceScream;     /* 0xD00: gol_vo_uwaaa */
    boss_Sound voiceTrouble;    /* 0xD80: gol_vo_yabai */
    boss_Sound demoSound;       /* 0xE00: gol_b_d011 */
    boss_FloatSlide unknown_E80;
    boss_ColorFlashBase flash;  /* 0xEA0 */
    boss_HitHistory hits;       /* 0xEE0 */
    s32 unknown_1170;           /* set to 0 when it begins to follow the player */
    f32 unknown_1174;           /* set to 1 at the same time */
    f32 reload;                 /* 0x1178: runs from shotWait down to 0, then the head shoots; twice as fast as the time */

    boss_GoliacHead();
    virtual ~boss_GoliacHead() throw();
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void interact();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
    virtual bool isViewOn();
    virtual u128 getViewPosition();
    virtual bool setView(I3dRender *render);
    virtual bool getViewSize(s32 *size);
};

/* sizeof is 0x1180. */

/* The body of Goliac: two arms and the base, objects of the scene whose lights glow. It does not fight. */
struct boss_Goliac : boss_bossBase {
    SceneryModel *rightArm; /* 0x124 */
    SceneryModel *leftArm;  /* 0x128 */
    SceneryModel *base;     /* 0x12C */
    boss_PaletteFade lights[3]; /* 0x130 */

    boss_Goliac();
    virtual ~boss_Goliac() throw() {}
    virtual void onKill();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0x1F0. */

enum boss_WeakState {
    WEAK_IDLE = 0,          /* "in preparation" */
    WEAK_OPEN = 1,          /* "unfolded": it can be hit */
    WEAK_STORED = 2         /* "stored": it was hit and is in the head */
};

/* One of the two keys on the sides of the head, its weak points. A hit with more than 4 of power knocks it in. */
struct boss_Weak : boss_bossBase {
    boss_bossBase *head;    /* 0x124 */
    const char *node;       /* 0x128: the point of the head where it sits */
    boss_PaletteFade lights; /* 0x12C: they glow with the beat of the spinner */
    boss_Spinner spinner;   /* 0x16C */
    f32 weakrotSpeed;       /* 0x180: from the table; not used */
    boss_Effect struck;     /* 0x190 */
    boss_Effect ring;       /* 0x270: fx_com_weak_hit */
    boss_Sound struckSound; /* 0x350 */
    boss_HitHistory hits;   /* 0x3D0 */

    boss_Weak(const char *name, boss_bossBase *head, const char *node);
    virtual ~boss_Weak() throw() {}
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual WorldMatrix getWorldMatrix();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0x660. */

enum boss_CannonState {
    CANNON_IDLE = 0,        /* "in preparation" */
    CANNON_SHOOT = 1        /* "normal" */
};

/* One of the two cannons in the floor beside the head. It comes up, shoots twice, goes down and waits,
 * until the cockpit of the head is hit. */
struct boss_Cannon : boss_bossBase {
    boss_PaletteFade lights; /* 0x124 */
    f32 wait;               /* 0x164: seconds below the floor, 6 */
    f32 turnShare;          /* 0x168: the part of the way to the player that it turns in one frame, 0.05 */
    boss_Sound upSound;     /* 0x170 */
    boss_Sound shotSound;   /* 0x1F0 */
    boss_Sound downSound;   /* 0x270 */
    boss_FloatSlide height; /* 0x2F0: units; -10 below the floor, 0 above */

    boss_Cannon(u128 position, f32 delay);
    virtual ~boss_Cannon() throw() {}
    virtual void doUpdate();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0x310. */

enum boss_FTDEMOState {
    TURTLE_IDLE = 0,        /* "in preparation" */
    TURTLE_ENTRANCE = 1,    /* "entrance" */
    TURTLE_ESCAPE = 2       /* "escape" */
};

/* The flying turtle and the two demos around it (boss::FTDEMO): it comes when the head is beaten, and when the player has jumped
 * into it, it carries them out of the stage. The head creates it. */
struct boss_FTDEMO : boss_bossBase {
    boss_Util_MotionCamera *camera; /* 0x124 */
    boss_DemoEvent event;   /* 0x130 */
    bool hasArrived;        /* 0x190: the entrance is over, the player can jump in */
    SceneryModel *hero;     /* 0x194: vhc_fts_pl_b or vhc_fts_pl_g, the player on the turtle in the demos */
    boss_Stream speech;     /* 0x198: D_S012_SATORU or D_S012_SAYAKA */
    boss_Effect burner[4];  /* 0x1A0: at the four legs */
    boss_Effect redLight[4]; /* 0x520 */
    boss_Sound engine;      /* 0x8A0: gol_a_turtle_LP */
    boss_Sound entrance1, entrance2, entrance3, entrance4, entrance5; /* 0x920: gol_a_turtle_d012_1 to 5 */
    boss_Sound engine2;     /* 0xBA0: gol_a_turtle_LP2 */
    boss_Sound escape1, escape2, escape3, escape4; /* 0xC20: gol_a_turtle_d013_1 to 4 */

    boss_FTDEMO();
    virtual ~boss_FTDEMO() throw();
    virtual void doUpdate();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0xE20. */

/* The manager of the stage sp1_b. */
struct boss_ManagerGoliac : boss_Manager {
    boss_Goliac *boss;      /* 0x5C */

    boss_ManagerGoliac(const Octaword &name) : boss_Manager(name) {}
    virtual ~boss_ManagerGoliac() throw() {}
};

/* sizeof is 0x60. */

/* matching device: these constructors write through the owner. */
inline boss_FloatSlide::boss_FloatSlide(boss_GoliacHead *owner)
{
    owner->unknown_E80.value = 0.0f;
    owner->unknown_E80.time = 0.0f;
    owner->unknown_E80.target = 0.0f;
    owner->unknown_E80.speed = 0.0f;
}

inline boss_FloatSlide::boss_FloatSlide(boss_Cannon *owner)
{
    owner->height.value = 0.0f;
    owner->height.time = 0.0f;
    owner->height.target = 0.0f;
    owner->height.speed = 0.0f;
}

inline boss_ColorFlashBase::boss_ColorFlashBase(boss_GoliacHead *owner)
{
    (s128 &)owner->flash.color = 0;
    owner->flash.colors = 0;
    owner->flash.loops = 1;
    owner->flash.strength = 1.0f;
    owner->flash.rate = 1.0f;
    owner->flash.index = 0;
    owner->flash.tick = 0;
}

inline boss_Spinner::boss_Spinner(boss_Weak *owner)
{
    owner->spinner.state = 0;
    owner->spinner.angle = 0.0f;
    owner->spinner.scale = 1.0f;
    owner->spinner.pulse = 0.0f;
    owner->spinner.time = 0.0f;
}

extern "C" {
/* The function of each state; doUpdate calls it in each frame. */
void boss_GoliacHead_stateDemo(boss_GoliacHead *self);
void boss_GoliacHead_stateDemo2(boss_GoliacHead *self);
void boss_GoliacHead_stateFound(boss_GoliacHead *self);
void boss_Cannon_stateShoot(boss_Cannon *self);
void boss_FTDEMO_stateEntrance(boss_FTDEMO *self);
void boss_FTDEMO_stateEscape(boss_FTDEMO *self);

/* Give the effects and sounds their names and places. */
void boss_GoliacHead_initEffects(boss_GoliacHead *self);
void boss_FTDEMO_initEffects(boss_FTDEMO *self);

boss_ManagerGoliac *boss_ManagerGoliac_create(const Octaword &name);
}

#endif
