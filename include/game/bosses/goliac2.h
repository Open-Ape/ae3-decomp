#ifndef GAME_BOSSES_GOLIAC2_H
#define GAME_BOSSES_GOLIAC2_H

/*
 * Goliac2, the fight against the large robot on the pillar (stage specter1_a, probably): it climbs and holds the flying turtle with the
 * player in its hand. In spite of its number it comes first: at its end the game goes on to specter1_b, where the head of the robot
 * waits (goliac.cpp). docs/game/bosses.md describes the fight.
 *
 *   boss_ManagerGoliac2        creates the demo, or the fight itself if the player starts again
 *   boss_StartDemo             the demo at the beginning; it creates boss_Goliac2 and boss_FlyingTatol
 *   boss_Goliac2               the robot
 *     boss_CameraCtrl          the clock of the fight: a camera motion of about two and a half minutes
 *     boss_StreamManagerGA2    the speech during the fight
 *     boss_WeakPointGoli2      the three keys: left arm, right arm, back
 *     boss_LaserGoli2          the six lasers of the arms
 *     boss_MissileGoli2        missiles that fall on the turtle
 *     BulletEntity_Goliac2     the shots of the six cannons
 *   boss_FlyingTatol           the turtle that the player stands on
 *
 * There are two spaces. In the world the turtle rests at the origin and everything else moves past it. In the space of the stage the
 * pillar rests. boss_CameraCtrl moves the scenery in every frame and writes the two matrices between them.
 */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/goliac2_parts.h"
#include "game/bosses/manager.h"
#include "game/entity/BulletEntity_Weapon.h"

/* ---- The shots of the cannons ---------------------------------------------------------------------------------------- */

/* The same as BulletEntity_WeaponLink, but no function gives it to others. */
struct BulletEntity_Goliac2Link {
    s32 shot;               /* 0 */
    BulletParams *params;
    u32 event;              /* 1: its time is over, 2: it hit an object, 3: it hit a wall, 4: it was hit */
    Entity *target;         /* what it hit */
    void *listener;         /* gets the events, or 0 (weapon_setListener) */
};

/* Refers to a running effect: valid as long as EffectHandle_isAlive says so. */
struct EffectReference {
    s16 number, generation;
};

/* A bullet that turns to the player while it is far away. Its vectors are in the space of the stage. boss_Goliac2_shoot creates it. */
struct BulletEntity_Goliac2 : Entity {
    u8 pad58[8];
    simd::Vector location;              /* 0x60: now ... */
    simd::Vector previous;              /* 0x70: ... and in the last frame */
    simd::Vector direction;             /* 0x80 */
    simd::Vector velocity;              /* 0x90: units per second */
    simd::Vector orientation;           /* 0xA0: quaternion */
    f32 timeLeft;                       /* 0xB0: seconds */
    f32 angle;                          /* 0xB4: around its direction, radians */
    BulletParams *params;               /* 0xB8 */
    BulletParams *ownParams;            /* 0xBC: always 0 */
    BulletEntity_Goliac2Link link;      /* 0xC0 */
    bool hitWall;                       /* 0xD4 */
    u8 padD5[0xB];
    simd::Vector wallNormal;            /* 0xE0 */
    s32 hitTest;                        /* 0xF0: always 0 */
    Entity *source;                     /* 0xF4: who fired it; it does not hit him */
    s64 serial;                         /* 0xF8 */
    bool active;                        /* 0x100: it can hit */
    u8 pad101[0xF];
    simd::Vector aimOffset;             /* 0x110: random, 15 long; it flies to this place beside the player */
    SceneryModel *model;                /* 0x120 */
    EffectReference trail;              /* 0x124: the effect behind it */

    BulletEntity_Goliac2(const Octaword &name, const char *kind, u128 point, u128 towards, Entity *source);
    virtual ~BulletEntity_Goliac2() throw() {}
    virtual void onKill();
    virtual void preDraw();
    virtual void interact();
    virtual void update();
};

/* sizeof is 0x130. */

struct boss_Goliac2;

/* ---- The times of the attacks ---------------------------------------------------------------------------------------- */

/*
 * When an attack begins and ends. The times stand in one row of b_GenelalFloatTbl.exdb, in seconds of the fight: begin, end, begin,
 * end, ... up to a zero. update goes on to the next one when its time has come.
 */
struct boss_AttackTimes {
    s32 index;              /* 0x04: the next column of the table */
    s32 row;                /* 0x08 */
    bool begins;            /* 0x0C: in this frame */
    bool ends;              /* 0x0D: in this frame */

    boss_AttackTimes() : index(0), begins(false), ends(true) {}
    /* matching device: the same fields, by the way that the owner gives. */
    boss_AttackTimes(s32 &index, bool &begins, bool &ends)
    {
        index = 0;
        begins = false;
        ends = true;
    }
    virtual void update(f32 now) asm("boss_AttackTimes_update"); /* under this name the class gets no table of its own, as in the game */
};

/* The lasers: row 1. */
struct boss_LaserTimes : boss_AttackTimes {
    boss_LaserTimes(boss_Goliac2 *owner);
};

/* The missiles: row 8. While it runs, there are new ones every 2.5 seconds. */
struct boss_MissileTimes : boss_AttackTimes {
    bool isDue;             /* 0x0E: in this frame */
    f32 time;               /* 0x10: seconds since the last one */
    bool runs;              /* 0x14 */

    boss_MissileTimes(boss_Goliac2 *owner);
};

/* The shots that the player can send back: row 10, every 5 seconds. */
struct boss_ReturnShotTimes : boss_AttackTimes {
    bool isDue;             /* 0x0E */
    f32 time;               /* 0x10 */
    bool runs;              /* 0x14 */

    boss_ReturnShotTimes(boss_Goliac2 *owner);
};

/* One of the six cannons: rows 2 to 7, every 0.7 seconds. */
struct boss_CannonTimes : boss_AttackTimes {
    bool runs;              /* 0x0E */
    bool isDue;             /* 0x0F */
    f32 time;               /* 0x10 */

    boss_CannonTimes() : runs(false), isDue(false), time(0.0f) {}
};

/* ---- Helpers of the robot -------------------------------------------------------------------------------------------- */

/*
 * The clock of the fight (boss::CameraCtrl). The camera motion sp1_b_ttl_cam_1 has the tracks of the pillar, of the eye and of the
 * point it looks at. Its time says how far the fight is; it runs in a loop as long as the player has not done what a state asks for.
 */
struct boss_CameraCtrl : boss_bossBase {
    boss_Motion *motion;    /* 0x124 */
    s32 rootTrack;          /* 0x128: jnt_root */
    s32 eyeTrack;           /* 0x12C: CAM_sp1_b_1 */
    s32 targetTrack;        /* 0x130: AIM_sp1_b_1 */
    u128 sway;              /* 0x140: how far the camera has followed the player */
    f32 loopStart;          /* 0x150: seconds; from loopEnd it goes back to loopStart */
    f32 loopEnd;            /* 0x154 */
    bool hasBegun;          /* 0x158 */

    boss_CameraCtrl(Octaword &name, u128 position);
    virtual ~boss_CameraCtrl() throw();
    virtual void doUpdate();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0x160. */

/* The speech at five fixed times of the fight (boss::StreamManagerGA2). */
struct boss_StreamManagerGA2 : boss_bossBase {
    f32 lastTime;           /* 0x124: the time of the fight in the last frame */
    f32 time;               /* 0x128: and now; the robot writes it */
    boss_Stream speech;     /* 0x12C */
    bool isWaiting;         /* 0x134: no update since the last preDraw: the game is paused */
    bool isPlaying;         /* 0x135 */
    s64 unknown_138;        /* 0x138: never written */

    boss_StreamManagerGA2(boss_Goliac2 *owner, Octaword &name, u128 position);
    virtual ~boss_StreamManagerGA2() throw() {}
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0x140. */

/* One of the three keys (boss::WeakPointGoli2): it takes damage up to 50, then it is gone. */
struct boss_WeakPointGoli2 : boss_bossBase {
    const char *node;       /* 0x124: the point of the robot where it sits */
    f32 unknown_128;        /* 0x128: 0 */
    boss_Goliac2 *owner;    /* 0x12C */
    f32 damage;             /* 0x130 */
    boss_Spinner spinner;   /* 0x134 */
    boss_PaletteFade lights; /* 0x148: they glow with the beat of the spinner */
    boss_Effect struck;     /* 0x190 */
    boss_Effect broken;     /* 0x270 */
    boss_Effect broken2;    /* 0x350 */
    boss_Effect ring;       /* 0x430: fx_com_weak_hit, twice as large; not started here */
    boss_Sound struckSound; /* 0x510 */
    boss_Sound brokenSound; /* 0x590: the same sound */
    boss_HitHistory hits;   /* 0x610: not used */

    boss_WeakPointGoli2(boss_Goliac2 *owner, const char *node);
    virtual ~boss_WeakPointGoli2() throw() {}
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual WorldMatrix getWorldMatrix();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);

    bool isDamaged() const { return damage != 0.0f; }
    bool isBroken() const { return damage >= 50.0f; }
};

/* sizeof is 0x8A0. */

enum boss_MissileGoli2State {
    MISSILE_GOLI2_IDLE = 0,     /* "in preparation" */
    MISSILE_GOLI2_FALL = 1
};

/* A missile (boss::Missile): it falls from 200 above on a point of the turtle, where two rings show its aim. */
struct boss_MissileGoli2 : boss_bossBase {
    u8 pad124[0x150 - 0x124];
    s64 serial;             /* 0x150: number of its hit; not used */
    SceneryModel *innerMark; /* 0x158: fx_sp1_shoujun1_m */
    SceneryModel *outerMark; /* 0x15C: fx_sp1_shoujun2_m, becomes smaller */
    f32 markSize;           /* 0x160: 1 to 0.5 */
    f32 markAngle;          /* 0x164: radians; stays 0 */
    u8 pad168[0x170 - 0x168];
    u128 target;            /* 0x170: on the back of the turtle, 14.3 high; before the start far away */
    u8 pad180[0x184 - 0x180];
    f32 speed;              /* 0x184: units per second, up; begins with -120 */
    f32 acceleration;       /* 0x188: units per second per second, up: -120 */
    u8 pad18C[0x190 - 0x18C];
    f32 unknown_190;        /* 0x190: 9800; this and the next four are not used */
    f32 unknown_194;        /* 0x194: 250 */
    f32 unknown_198;        /* 0x198: 100 */
    f32 unknown_19C;        /* 0x19C: 980 */
    f32 unknown_1A0;        /* 0x1A0: -200 */
    boss_Effect jet;        /* 0x1B0 */
    boss_Sound shotSound;   /* 0x290 */
    boss_Sound flySound;    /* 0x310 */
    boss_Sound hitSound;    /* 0x390 */

    boss_MissileGoli2(u128 position, u128 direction, f32 delay);
    virtual ~boss_MissileGoli2() throw() {}
    virtual void onKill();
    virtual void interact();
    virtual WorldMatrix getWorldMatrix();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0x410. */

/* The comments give the names in the game. */
enum boss_LaserGoli2State {
    LASER_GOLI2_IDLE = 0,       /* "in preparation" */
    LASER_GOLI2_FIRE = 1,       /* "to fire": it becomes longer and longer */
    LASER_GOLI2_STOP = 2        /* "stop": it becomes thinner until it is gone */
};

/* A laser at one of the six points of the arms (boss::LaserGoli2). origin and direction are in the space of the stage. */
struct boss_LaserGoli2 : boss_bossBase {
    f32 length;             /* 0x124: units */
    f32 width;              /* 0x128 */
    s32 look;               /* 0x12C: 0 or 1, the names of the effects; always 0 */
    void *skeleton;         /* 0x130: of the robot */
    const char *node;       /* 0x134 */
    u8 pad138[0x140 - 0x138];
    boss_Effect tip;        /* 0x140: at the far end */
    boss_Effect muzzle;     /* 0x220 */
    boss_Effect muzzle2;    /* 0x300 */
    boss_Effect struck;     /* 0x3E0: where it hits the player */

    boss_LaserGoli2(void *skeleton, const char *node);
    virtual ~boss_LaserGoli2() throw() {}
    virtual void onKill();
    virtual void interact();
    virtual WorldMatrix getWorldMatrix();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0x4C0. */

/* ---- The robot ------------------------------------------------------------------------------------------------------- */

/* The comments give the names in the game. The even states from 2 on wait for the player, the odd ones play what follows. */
enum boss_Goliac2State {
    GOLIAC2_IDLE = 0,           /* "in preparation" */
    GOLIAC2_START = 1,          /* "normal start": it climbs and takes hold of the turtle after 24 seconds */
    GOLIAC2_GRIP = 2,           /* "loop of holding on": the player has to hit the three fingers */
    GOLIAC2_RELEASE = 3,        /* "the grip opens" */
    GOLIAC2_RIGHT = 4,          /* "loop of the right weak point" */
    GOLIAC2_RIGHT_END = 5,      /* "the right weak point opens" */
    GOLIAC2_LEFT = 6,           /* "loop of the left weak point" */
    GOLIAC2_LEFT_END = 7,       /* "the left weak point opens" */
    GOLIAC2_BACK = 8,           /* "loop of the weak point in the back" */
    GOLIAC2_BACK_END = 9        /* "the weak point in the back opens": then the stage specter1_b follows */
};

/* The three fingers of the hand that holds the turtle. */
struct boss_Goliac2Fingers {
    bool isOpen[3];         /* 0x00: it has taken a damage of 35 */
    f32 damage[3];          /* 0x04 */
    f32 angle[3];           /* 0x10: how far it is open, radians; up to 0.5 */
    boss_HitHistory hits[3]; /* 0x20: not used, the robot has its own */

    boss_Goliac2Fingers();
};

/* The robot (boss::Goliac2). boss_ManagerGoliac2 or boss_StartDemo creates it. */
struct boss_Goliac2 : boss_bossBase {
    boss_Puppet *pillar;    /* 0x124: sp1_b_hasira, what it climbs */
    boss_WeakPointGoli2 *leftKey;   /* 0x128 */
    boss_WeakPointGoli2 *rightKey;  /* 0x12C */
    boss_WeakPointGoli2 *backKey;   /* 0x130 */
    boss_CameraCtrl *clock; /* 0x134 */
    boss_LaserGoli2 *lasers[6]; /* 0x138: or 0 */
    boss_Motion *armMotion; /* 0x150: atk_cube1 to 5, how the arms and barrels move */
    f32 armMotionStart;     /* 0x154: seconds of the fight */
    s32 dropsAllMissiles;   /* 0x158: dropMissiles leaves no field out if it is set; always 0 */
    u8 pad15C[0x160 - 0x15C];
    boss_StreamManagerGA2 *speech; /* 0x160 */
    SceneryModel *fingerModels[3]; /* 0x164 */
    boss_ColorFlash flash[3];   /* 0x170: of the fingers */
    f32 enemyTime;          /* 0x230: seconds since an enemy came */
    f32 warpTime;           /* 0x234: seconds that the effects of its arrival still last */
    f32 lastTime;           /* 0x238: the time of the fight in the last frame */
    f32 enemyInterval;      /* 0x23C: 3 seconds */
    s32 enemyLimit;         /* 0x240: 2 enemies at a time */
    boss_Effect grab;           /* 0x250 */
    boss_Effect fingerHit1, fingerHit2, fingerHit3; /* 0x330 */
    boss_Effect fingerSmoke1, fingerSmoke2, fingerSmoke3; /* 0x5D0: at the same time; probably smoke */
    boss_Effect rightBurner;    /* 0x870 */
    boss_Effect leftBurner;     /* 0x950 */
    boss_Effect enemyWarp;      /* 0xA30: where an enemy comes in */
    boss_Effect enemyWarp2;     /* 0xB10 */
    boss_Sound climbSound;      /* 0xBF0: gol_a_grab */
    boss_Sound catchSound;      /* 0xC70 */
    boss_Sound fingerDamageSound; /* 0xCF0 */
    boss_Sound fingerBreakSound; /* 0xD70 */
    boss_Sound hatchOpenSound;  /* 0xDF0 */
    boss_Sound laserSound;      /* 0xE70 */
    boss_Sound laserEndSound;   /* 0xEF0 */
    boss_Sound hatchCloseSound; /* 0xF70 */
    boss_Sound rightArmBreakSound; /* 0xFF0 */
    boss_Sound leftArmBreakSound; /* 0x1070 */
    boss_Sound jetStartSound;   /* 0x10F0 */
    boss_Sound jetStopSound;    /* 0x1170 */
    boss_Sound unused_11F0, unused_1270, unused_12F0, unused_1370, unused_13F0;
    boss_Sound turtleSound;     /* 0x1470: gol_a_turtle_LP */
    /* the turtle in the phases of the fight */
    boss_Sound turtle01_1, turtle01_2, turtle01_3, turtle01_4, turtle01_5; /* 0x14F0: gol_a_turtle_01_1 ... */
    boss_Sound turtle02_1, turtle02_2; /* 0x1770 */
    boss_Sound turtle03_1, turtle03_2, turtle03_3, turtle03_4, turtle03_5; /* 0x1870 */
    boss_Sound turtle04;        /* 0x1AF0 */
    boss_Sound turtle05;        /* 0x1B70 */
    boss_Sound turtle06;        /* 0x1BF0 */
    boss_Sound turtle07_1, turtle07_2, turtle07_3, turtle07_4; /* 0x1C70 */
    boss_Sound voiceUwa;        /* 0x1E70: gol_vo_uwa and so on: the voice of the pilot, Specter (probably) */
    boss_Sound voiceKusoo;      /* 0x1EF0 */
    boss_Sound voiceMituketa;   /* 0x1F70 */
    boss_Sound voiceYabai;      /* 0x1FF0 */
    boss_Sound voiceYamero;     /* 0x2070 */
    boss_Sound voiceDouda;      /* 0x20F0 */
    boss_Sound voiceUwaaa;      /* 0x2170 */
    boss_Sound enemyWarpSound;  /* 0x21F0 */
    boss_HitHistory hits[3];    /* 0x2270: of the fingers */
    boss_HitList hitList;       /* 0x2A20 */
    boss_Goliac2Fingers fingers; /* 0x2E30 */
    boss_LaserTimes laserTimes; /* 0x3600 */
    boss_MissileTimes missileTimes; /* 0x3610 */
    boss_ReturnShotTimes returnShotTimes; /* 0x3628 */
    boss_CannonTimes cannonTimes[6]; /* 0x3640 */

    boss_Goliac2(s32 startState);
    virtual ~boss_Goliac2() throw();
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void interact();
    virtual WorldMatrix getWorldMatrix();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0x36C0. */

/* ---- The turtle and the demo ----------------------------------------------------------------------------------------- */

/* The turtle that carries the player through the fight (boss::FlyingTatol). It stays at the origin of the world. Its states have the
 * names "in preparation", "going up and swinging", "caught and fixed", but it stays in the first. */
struct boss_FlyingTatol : boss_bossBase {
    SceneryModel *floor;    /* 0x124: vhc_fts_cube, what the player stands on (probably) */
    s32 unknown_128;
    SceneryModel *hero;     /* 0x12C: the object of the scene for the player; 48 units in front of the middle */
    boss_Effect burner[4];  /* 0x130: at the four legs */
    boss_Effect unused_4B0[4];

    boss_FlyingTatol();
    virtual ~boss_FlyingTatol() throw();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0x830. */

/* The demo at the beginning (boss::StartDemo): the turtle flies to the robot, which climbs the pillar. Any other state than 0 ends it;
 * the number is the state in which the robot begins. */
struct boss_StartDemo : boss_bossBase {
    boss_DemoEvent event;   /* 0x130 */
    boss_Util_MotionCamera *camera; /* 0x190 */
    boss_Puppet *robot;     /* 0x194: from the third motion of the camera on */
    boss_Puppet *pillar;    /* 0x198 */
    SceneryModel *floor;    /* 0x19C: vhc_fts_cube */
    SceneryModel *hero;     /* 0x1A0: the object of the scene for the player */
    boss_Stream speech;     /* 0x1A4 */
    boss_Effect burner[4];  /* 0x1B0 */
    boss_Sound engine;      /* 0x530 */
    boss_Sound climbSound[3]; /* 0x5B0: 2.8, 6.1 and 9.2 seconds after the robot has come */

    boss_StartDemo();
    virtual ~boss_StartDemo() throw();
    virtual void onKill();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0x730. */

/* The manager of the stage. */
struct boss_ManagerGoliac2 : boss_Manager {
    boss_Goliac2 *boss;     /* 0x5C: only if it was created without the demo */
    u8 pad60[0x70 - 0x60];

    boss_ManagerGoliac2(const Octaword &name);
    virtual ~boss_ManagerGoliac2() throw() {}
};

/* sizeof is 0x70. */

/* matching device: these constructors write through the owner. */
inline boss_LaserTimes::boss_LaserTimes(boss_Goliac2 *owner)
    : boss_AttackTimes(owner->laserTimes.index, owner->laserTimes.begins, owner->laserTimes.ends)
{
    owner->laserTimes.row = 1;
}

inline boss_MissileTimes::boss_MissileTimes(boss_Goliac2 *owner)
    : boss_AttackTimes(owner->missileTimes.index, owner->missileTimes.begins, owner->missileTimes.ends)
{
    owner->missileTimes.runs = false;
    owner->missileTimes.row = 8;
}

inline boss_ReturnShotTimes::boss_ReturnShotTimes(boss_Goliac2 *owner)
    : boss_AttackTimes(owner->returnShotTimes.index, owner->returnShotTimes.begins, owner->returnShotTimes.ends)
{
    owner->returnShotTimes.runs = false;
    owner->returnShotTimes.row = 10;
}

inline boss_Spinner::boss_Spinner(boss_WeakPointGoli2 *owner)
{
    owner->spinner.state = 0;
    owner->spinner.angle = 0.0f;
    owner->spinner.scale = 1.0f;
    owner->spinner.pulse = 0.0f;
    owner->spinner.time = 0.0f;
}

extern "C" {
boss_ManagerGoliac2 *boss_ManagerGoliac2_create(const Octaword &name);
BulletEntity_Goliac2 *BulletEntity_Goliac2_create(const Octaword &name, const char *kind, u128 point, u128 towards, Entity *source);

/* The function of each state; doUpdate calls it in each frame. */
void boss_Goliac2_stateStart(boss_Goliac2 *self);
void boss_Goliac2_stateGrip(boss_Goliac2 *self);
void boss_Goliac2_stateRelease(boss_Goliac2 *self);
void boss_Goliac2_stateRight(boss_Goliac2 *self);
void boss_Goliac2_stateRightEnd(boss_Goliac2 *self);
void boss_Goliac2_stateLeft(boss_Goliac2 *self);
void boss_Goliac2_stateLeftEnd(boss_Goliac2 *self);
void boss_Goliac2_stateBack(boss_Goliac2 *self);
void boss_Goliac2_stateBackEnd(boss_Goliac2 *self);
void boss_MissileGoli2_stateFall(boss_MissileGoli2 *self);
void boss_LaserGoli2_stateFire(boss_LaserGoli2 *self);
void boss_LaserGoli2_stateStop(boss_LaserGoli2 *self);

/* Give the effects and sounds their names and places. */
void boss_Goliac2_initEffects(boss_Goliac2 *self);
void boss_FlyingTatol_initEffects(boss_FlyingTatol *self);
void boss_StartDemo_initEffects(boss_StartDemo *self);
void boss_LaserGoli2_initEffects(boss_LaserGoli2 *self, s32 look);

/* Parts of boss_Goliac2::doUpdate. */
void boss_Goliac2_moveArms(boss_Goliac2 *self);
void boss_Goliac2_runAttacks(boss_Goliac2 *self);
void boss_Goliac2_runTimeline(boss_Goliac2 *self);
void boss_Goliac2_playGrabSounds(boss_Goliac2 *self);

/* The attacks. now: seconds of the fight. */
void boss_AttackTimes_update(boss_AttackTimes *self, f32 now);
void boss_Goliac2_startLasers(boss_Goliac2 *self);
void boss_Goliac2_stopLasers(boss_Goliac2 *self);
void boss_Goliac2_dropMissiles(boss_Goliac2 *self);
void boss_Goliac2_shootReturnShot(boss_Goliac2 *self);
void boss_Goliac2_shoot(boss_Goliac2 *self, s32 cannon);

/* Count the seconds between two shots. */
void boss_MissileTimes_count(boss_MissileTimes *self);
void boss_ReturnShotTimes_count(boss_ReturnShotTimes *self);
void boss_CannonTimes_count(boss_CannonTimes *self);
}

#endif
