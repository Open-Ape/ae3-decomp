#ifndef GAME_BOSSES_YELLOW_H
#define GAME_BOSSES_YELLOW_H

/*
 * The yellow boss (boss_Yellow), a wrestler who fights with his palms, his feet and shuriken from his chest ("Janet"), and
 * what belongs to his stage:
 *
 *   boss_ManagerYellow       creates boss_Yellow and boss_Gimmic
 *   boss_Gimmic              a block with a button that the player pushes along x
 *   boss_Wall                the wall that comes out when he leaves his perch
 *   boss_FallObjct           the lantern that falls on him when the block is at its end
 *   boss_Giar                four gears that turn while the lantern falls
 *   boss_JanetWeapon         one shuriken
 *   boss_EnemyManagerYellow  sends enemies into the fight
 *
 * boss_Yellow creates the last five. The arena goes from x = -115 to 115 and from z = -65
 * to 75; he keeps 10 units away from its sides. docs/game/bosses.md tells the whole fight.
 */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/boss_base.h"
#include "game/bosses/manager.h"
#include "game/entity/RopeEntity.h"

/* ---- The table of the fight ---- */

/*
 * One row of b_YellowParam.exdb: row 1 when he is fought again (boss_isRematch), else row 0. The names are the ones of the
 * columns. The number behind each is what the game takes if the column is missing (Exdbb_YellowParam_readRow); the real numbers are on the
 * disc.
 */
struct boss_YellowParam {
    simd::Octaword name;
    f32 JanetJumpGravity;   /* 0x20, 0: the jump to the perch and back */
    f32 JanetJumpHight;     /* 0x24, 0: no effect, boss_Throw_solve works the height out */
    f32 JanetJumpTime;      /* 0x28, 0: seconds */
    f32 JanetJumpVelocity;  /* 0x2C, 0: no effect, boss_Throw_solve works the speed out */
    f32 Wall_startDelay;    /* 0x30, 2.0: seconds until the wall comes out */
    f32 damageBlinking;     /* 0x34, 2.0: seconds he blinks after damage */
    f32 dmgStackLimit;      /* 0x38, 25: not used */
    f32 emRespownTime;      /* 0x3C, 5.0: seconds until the next enemy */
    f32 haritePredict;      /* 0x40, 0: seconds; the blow comes this much earlier than hariteWait says */
    f32 hariteSpeed;        /* 0x44, 0: units per second */
    f32 hariteWait;         /* 0x48, 0: he aims hariteWait - haritePredict seconds */
    f32 hitStopTime;        /* 0x4C, 0.1: not used */
    f32 janetBoot;          /* 0x50, 20: seconds between two attacks "janet" */
    f32 jumpGravity;        /* 0x54, 0: units per second squared */
    f32 jumpHight;          /* 0x58, 0: no effect, as JanetJumpHight */
    f32 jumpTime;           /* 0x5C, 0: seconds */
    f32 jwColRadius;        /* 0x60, 2.0: how near a shuriken hits */
    f32 jwRot;              /* 0x64, 16: radians per second */
    f32 jwScale;            /* 0x68, 0.5 */
    f32 jwSpeed;            /* 0x6C, 200: units per second */
    f32 moveSpeed;          /* 0x70, 0: units per second */
    f32 moveTimeMax;        /* 0x74, 0: seconds of one side step */
    f32 moveTimeMin;        /* 0x78, 0 */
    f32 nockBackRate;       /* 0x7C, 2.0: speed of the push after a hit, times the power of the hit */
    f32 nockBackTime;       /* 0x80, 2.0: seconds */
    f32 specialAttackDamage; /* 0x84, 50: energy that the lantern takes */
    f32 stepAngle;          /* 0x88, 0: degrees, by how much a kabuki step misses the direction to the player */
    f32 stepSpeed;          /* 0x8C, 0: units per second */
    f32 yelHPMax;           /* 0x90, 100: energy */
    s32 emZakoMax;          /* 0x94, 3: enemies at the same time */
};

/* The number of the table among all loaded tables. */
struct boss_YellowTable {
    s32 number;
};

/* ---- What a boss is made of. The files common_*.cpp and attachments.cpp of the bosses own these parts. ---- */

/* A row of a table of motions. */
struct boss_MotionEntry {
    const char *name;       /* the name in this table: "Harite0" */
    const char *motion;     /* the name in the library of all motions: "bos_yel_harite1_m" */
    const char *next;       /* the motion that follows, or 0 */
    bool loops;             /* begins again at its end */
};

/* What effects, sounds and the shaking of the camera have in common: they start at once or after a delay. */
struct boss_Attachment {
    const void *vtable;
    char node[0x20];        /* 0x04: the point of the model where it is */
    const WorldMatrix *offset; /* 0x24 */
    f32 delay;              /* 0x28: seconds until the start */
    boss_bossBase *owner;   /* 0x2C */
    s32 place;              /* 0x30: 1 the position of the owner, 8 the point of its model */
    s32 ownerState;         /* 0x34 */
    bool usesOffset;        /* 0x38 */
    bool stopsWithIt;       /* 0x39 */
    bool runsWithoutOwner;  /* 0x3A */
};

struct boss_Effect : boss_Attachment {
    simd::Octaword name;    /* 0x40 */
    u128 position;          /* 0x60 */
    u8 pad70[0xE0 - 0x70];

    boss_Effect() throw();
    boss_Effect(bool) throw() {}
    ~boss_Effect() throw();
};

struct boss_Sound : boss_Attachment {
    simd::Octaword name;    /* 0x40 */
    u128 position;          /* 0x60 */
    u8 pad70[0x79 - 0x70];
    bool atOwner;           /* 0x79: comes from the position of the owner; true at first */
    bool shared;            /* 0x7A: of all sounds with this flag only one plays at a time: the voice of the boss */
    bool replaces;          /* 0x7B: a shared sound that ends the one before it */
    bool loops;             /* 0x7C */

    boss_Sound() throw();
    /* matching device: for the shuriken, whose constructor calls the ones of its parts itself */
    boss_Sound(bool) throw() {}
    ~boss_Sound() throw();
};

/* Shakes the picture. */
struct boss_CameraShake : boss_Attachment {
    f32 height;             /* 0x3C: units */
    f32 swings;             /* 0x40: number of swings */
    f32 seconds;            /* 0x44 */
    f32 unknown_48;

    boss_CameraShake() throw();
    ~boss_CameraShake() throw();
};

/* The lamp on the helmet: it shows how much energy is left. */
struct boss_Lamp {
    u8 pad00[0x10];
    boss_Effect red;        /* 0x10 */
    boss_Effect yellow;     /* 0xF0 */
    boss_Effect blue;       /* 0x1D0 */

    boss_Lamp() throw();
};

/* Stars around the head of a beaten boss. */
struct boss_DizzyStars {
    u8 pad00[0x10];
    boss_Effect effect;     /* 0x10 */

    boss_DizzyStars() throw();
};

/* A speed that runs out after some time: the push after a hit. */
struct boss_Push {
    const void *vtable;
    f32 time;               /* 0x04: seconds left */
    simd::Vector direction; /* 0x10 */
    u128 step;              /* 0x20: the way of this frame */
    u8 pad30[0x70 - 0x30];
    f32 speed;              /* 0x70: units per second */

    boss_Push() throw();
    ~boss_Push() throw();
};

/* The energy. It is kept under a name, so that the next fight can go on with it. */
struct boss_Energy {
    const void *vtable;
    f32 energy;             /* 0x04 */
    f32 before;             /* 0x08: at the end of the last frame; one frame takes only one hit from it */
    f32 full;               /* 0x0C */
    const char *name;       /* 0x10 */
    bool isKept;            /* 0x14 */

    boss_Energy(struct boss_Yellow *const owner) throw();
    ~boss_Energy() throw();
};

/* Colors the model for a moment after a hit. */
struct boss_ColorFlash {
    const void *vtable;
    u128 color;             /* 0x10 */
    const void *keys;       /* 0x20 */
    s32 loops;              /* 0x24 */
    f32 strength;           /* 0x28 */
    f32 speed;              /* 0x2C */
    s32 index, frame;       /* 0x30 */
    void *model;            /* 0x38 */

    boss_ColorFlash(struct boss_Yellow *const owner) throw();
    ~boss_ColorFlash() throw();
};

/* Decides from the power of a hit what the boss does; tells it the boss_HitListener one frame later. */
struct boss_HitReaction {
    const void *vtable;
    u8 pad04[0x0B - 0x04];
    bool flinches;          /* 0x0B: hits interrupt what he does */
    bool addsUp;            /* 0x0C: hits close together count as one */
    u8 pad0D[0x20 - 0x0D];

    boss_HitReaction() throw();
    ~boss_HitReaction() throw();
};

/* The energy of the player in the last frame. */
struct boss_PlayerEnergy {
    f32 energy;

    boss_PlayerEnergy() throw();
};

/* The last eight hits, so that one blow counts once. */
struct boss_HitHistory {
    Hit entry[8];
    s32 next;               /* 0x280: where the next one goes */

    boss_HitHistory() throw();
};

/* The hits that the boss deals in this frame; interact delivers them. */
struct boss_HitList {
    s32 count;
    bool hit;               /* 0x04: one of them hit the player */
    u128 request[0x40];     /* 0x10: eight of 0x80 bytes */

    boss_HitList() throw();
};

/* Shapes of the boss for the hit tests of this frame. */
struct boss_ShapeList {
    s32 count;
    u128 shape[0x48];       /* 0x10: eight of 0x90 bytes */

    boss_ShapeList() throw();
};

/* While it runs, the rest of the game waits. */
struct boss_DemoEvent {
    const void *vtable;
    WorldMatrix place;      /* 0x10 */
    bool hasPlace, keepsPlayer, runs; /* 0x50 */

    boss_DemoEvent() throw();
    ~boss_DemoEvent() throw();
};

/* A throw under constant gravity; boss_Throw_solve finds two unknown fields. */
struct boss_Throw {
    f32 start;              /* height at the beginning */
    f32 end;                /* height where it lands */
    f32 time;               /* seconds */
    f32 peak;               /* greatest height */
    f32 gravity;
    f32 speed;              /* upward, at the beginning */

    boss_Throw(f32 start, f32 end, f32 time, f32 peak, f32 gravity, f32 speed)
        : start(start), end(end), time(time), peak(peak), gravity(gravity), speed(speed) {}
};

/* A model with a skeleton that plays motions by the names of a table. boss_bossBase::model of a boss is one. */
struct boss_Puppet {
    u8 pad00[0x40];
    u128 position;          /* 0x40 */
    u128 direction;         /* 0x50: level, length 1 */
    u8 pad60[0xAC - 0x60];
    bool unknown_AC;        /* for the lantern 0, for the boss 1 */
    bool unknown_AD;
    u8 padAE[2];
    f32 unknown_B0;
    f32 unknown_B4;
    u8 padB8[0x114 - 0xB8];
    f32 fadeSeconds;        /* 0x114: from one motion to the next */
    u8 pad118[0x11D - 0x118];
    bool paused;            /* 0x11D: of the first of two slots, which are 0x4C bytes apart */
    u8 pad11E[0x180 - 0x11E];
    WorldMatrix matrix;     /* 0x180 */
    u8 pad1C0[0x1F0 - 0x1C0];

    boss_Puppet(void *owner, const simd::Octaword &model, const boss_MotionEntry *motions, s32 motionCount) throw();
    ~boss_Puppet() throw();
};

/* A curve through three points. */
struct boss_Curve {
    WorldMatrix basis[2];
    u128 point;             /* 0x80: at t, if flags has bit 0 */
    u128 tangent;           /* 0x90: if flags has bit 1 */
    void *coefficients;     /* 0xA0 */
    f32 t;                  /* 0xA4: 0 to 1 */
    s32 flags;              /* 0xA8 */
    s32 closed;             /* 0xAC */

    boss_Curve()
    {
        Matrix_construct(&basis[0]);
        Matrix_construct(&basis[1]);
    }
};

/* The base classes of a boss through which others talk to it. */

/* The part that query("monkey") gives out: how others see the boss as a monkey, for example the net. */
struct boss_MonkeyPart {
    virtual void *getProfile() = 0;         /* 0x00: its row of monkeyprofile.exdb */
    virtual s32 getMonkeyValue04() = 0;     /* 0x04 */
    virtual f32 getMonkeyValue08() = 0;     /* 0x08 */
    virtual f32 getMonkeyValue0C() = 0;     /* 0x0C */
    virtual void followNet(u128 key, const WorldMatrix *net) = 0; /* 0x10: the net moves the caught monkey */
    virtual void onMonkey14() = 0;          /* 0x14 */
    virtual s32 getMonkeyValue18() = 0;     /* 0x18 */
    virtual void onMonkey1C() = 0;          /* 0x1C */
    virtual void onCaught() = 0;            /* 0x20 */
};

/* Hears from boss_HitReaction what the hits of a frame did. */
struct boss_HitListener {
    virtual void onHitEffect();             /* 0x00 */
    virtual void onDamage(f32 power);       /* 0x04: every hit */
    virtual void onSmallFlinch();           /* 0x08 */
    virtual void onFlinch();                /* 0x0C: power from 5 to 14 */
    virtual void onInterrupt();             /* 0x10: every hit while it flinches, except within a series */
    virtual void onKnockDown();             /* 0x14: power from 14, or a series of hits with 10 together */
    virtual void onStrongHit();             /* 0x18 */
};

/* Hears from boss_PlayerEnergy_watch that the player lost energy. */
struct boss_PlayerListener {
    virtual void onPlayerHurt();            /* 0x00 */
    virtual void onPlayerBeaten();          /* 0x04 */
};

/* ---- The stage ---- */

/* The manager of the fight; the script of the stage makes it with the name "yellow". */
struct boss_ManagerYellow : boss_Manager {
    s32 unknown_5C;
    struct boss_Yellow *boss; /* 0x60 */

    boss_ManagerYellow(const simd::Octaword &name) : boss_Manager(name) {}
    virtual ~boss_ManagerYellow() throw() {}
};

enum boss_GimmicState {         /* the names are the game's, boss_Gimmic_stateNames */
    GIMMIC_PREPARING = 0,
    GIMMIC_PUSHABLE = 1,
    GIMMIC_RETURN = 2,          /* moves out again and cannot be pushed */
    GIMMIC_STOP = 3             /* at the end of its way; the button sinks in, and the block rests for some seconds */
};

/*
 * A block with a button on it (its scenery is a_boss3_a_oseru_base, "oseru" = can be pushed). The player pushes it along x;
 * from x = -15 on it moves by itself. At its end the button sinks in and the lantern falls. That counts only while the boss
 * lies on the floor (YELLOW_JANET_DAMAGE): then his state becomes the demo.
 */
struct boss_Gimmic : boss_bossBase {
    f32 buttonDepth;        /* 0x124: how far the button is moved along z of the block, units: 0 out, negative in */
    SceneryModel *button;   /* 0x128 */
    SceneryModel *grid;     /* 0x12C: a_boss3_a_saku, a fence; only created and removed here */
    struct boss_Yellow *boss; /* 0x130 */
    bool touched;           /* 0x134: by the player in this frame */
    bool wasTouched;        /* 0x135: in the last frame */
    f32 outX;               /* 0x138: x where it is out, -161 */
    f32 inX;                /* 0x13C: x where it is pushed in, 15 */
#ifndef VERSION_SCPS_15096
    f32 step;               /* 0x140: units, the way of the last push; it goes on with it */
#endif

    boss_Gimmic(struct boss_Yellow *boss);
    virtual ~boss_Gimmic() throw() {}
    virtual void onKill();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

enum boss_WallState {
    WALL_PREPARING = 0,
    WALL_BACK = 1,
    WALL_COME_OUT = 2,
    WALL_GO_BACK = 3
};

/* The wall. It comes out along x when the boss jumps or falls from his perch and goes back when the player is on the floor of the
 * arena again. */
struct boss_Wall : boss_bossBase {
    f32 speed;              /* 0x124: units per second, 20 */
    bool playerOnFloor;     /* 0x128 */
    f32 startDelay;         /* 0x12C: seconds */
    boss_ShapeList floor;   /* 0x130: a box in which onTouch notices the player */

    boss_Wall(simd::Octaword *nameSpace, u128 position);
    virtual ~boss_Wall() throw() {}
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

enum boss_FallObjctState {
    LANTERN_PREPARING = 0,
    LANTERN_HANGS = 1,
    LANTERN_FALLS = 2
};

/* The lantern above the arena. */
struct boss_FallObjct : boss_bossBase {
    u8 unknown_124[0x150 - 0x124];

    boss_FallObjct(simd::Octaword *nameSpace, simd::Octaword *modelSpace, u128 position);
    virtual ~boss_FallObjct() throw() {}
    virtual void doUpdate();
    virtual const char *getStateName(s32 state);
};

/* Sends enemies into the fight through the object enemy_generator0 of the stage. */
struct boss_EnemyManagerYellow : boss_bossBase {
    f32 time;               /* 0x124: seconds since the last enemy */
    f32 interval;           /* 0x128: seconds */
    s32 most;               /* 0x12C: enemies at the same time */

    boss_EnemyManagerYellow(simd::Octaword *nameSpace, u128 position);
    virtual ~boss_EnemyManagerYellow() throw() {}
    virtual void doUpdate();
    virtual const char *getStateName(s32 state);
};

/* A vector whose constructor does nothing. */
struct boss_PlainVector {
    simd::Vector v;
    boss_PlainVector() {}
};

enum boss_GiarState {
    GEARS_PREPARING = 0,
    GEARS_STAND = 1,
    GEARS_TURN = 2
};

/* The four gears behind the arena. */
struct boss_Giar : boss_bossBase {
    SceneryModel *gear[4];  /* 0x124 */
    boss_PlainVector place[4]; /* 0x140 */
    f32 angle[4];           /* 0x180: radians */
    f32 speed[4];           /* 0x190: radians per second; the debug menu changes it */

    boss_Giar();
    virtual ~boss_Giar() throw() {}
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

/* Four vectors. matching device: the loop over their empty constructors is written out */
struct boss_FourVectors {
    simd::Vector v[4];
    boss_FourVectors() { for (s32 n = 3; n != -1; --n) {} }
};

/* A shuriken. It flies along a curve to a place near the player and stays there until the attack is over; some have a rope. */
struct boss_JanetWeapon : boss_bossBase {
    u128 place;             /* 0x130 */
    u128 firstPlace;        /* 0x140: where it began; nothing reads it */
    f32 flightSpeed;        /* 0x150: units per second, 0 when it has arrived */
    f32 angle;              /* 0x154: radians */
    f32 turnSpeed;          /* 0x158: radians per second */
    Entity *source;         /* 0x15C: the boss */
    RopeEntity *rope;       /* 0x160: or 0 */
    u128 start;             /* 0x170: the three points of the curve */
    u128 end;               /* 0x180 */
    u128 middle;            /* 0x190 */
    boss_Curve curve;       /* 0x1A0 */
    boss_FourVectors unknown_250;
    s32 unknown_290;
    s64 serial;             /* 0x298: the same for all hits of this shuriken */
    f32 jwSpeed;            /* 0x2A0: see boss_YellowParam */
    f32 jwRot;              /* 0x2A4 */
    f32 jwColRadius;        /* 0x2A8 */
    f32 jwScale;            /* 0x2AC */
    boss_Effect landing;    /* 0x2B0: fx_bs3_shuri_m */
    boss_Sound landingSound; /* 0x390 */

    boss_JanetWeapon(u128 start, u128 target, Entity *source, bool hasRope, f32 bend);
    virtual ~boss_JanetWeapon() throw() {}
    virtual void interact();
    virtual WorldMatrix getWorldMatrix();
    virtual void doUpdate();
    virtual void doPreDraw();
};

/* ---- The boss ---- */

enum boss_YellowState {         /* the names are the game's, boss_Yellow_stateNames */
    YELLOW_PREPARING = 0,       /* does nothing; also after the fight was lost */
    YELLOW_CHOOSE = 1,          /* "demo running": chooses an attack at once */
    YELLOW_WAIT = 2,
    YELLOW_MOVE = 3,            /* one step to the side */
    YELLOW_JUMP = 4,            /* jumps to a distant part of the arena */
    YELLOW_KABUKI_STEP = 5,     /* three steps with shock waves */
    YELLOW_HARITE = 6,          /* runs at the player with his palm */
    YELLOW_JANET = 7,           /* on his perch, throws shuriken */
    YELLOW_DAMAGE = 8,
    YELLOW_DAMAGE1 = 9,         /* the same after a stronger hit */
    YELLOW_JANET_DAMAGE = 10,   /* fell from his perch, lies on the floor for five seconds */
    YELLOW_DOWN_DAMAGE = 11,    /* hit while he lay on the floor */
    YELLOW_DEFEATED = 12,       /* no energy left, waits for the net */
    YELLOW_JANET_DEFEATED = 13, /* nothing begins it */
    YELLOW_DEMO = 14,           /* the lantern falls on him */
    YELLOW_JANET_TEST = 15,     /* nothing begins it: goes to the middle and on to YELLOW_JANET */
    YELLOW_WEAK_POINT_HIT = 16, /* hit at the palm while he aims */
    YELLOW_CAUGHT = 17          /* has no name: shrinks and disappears */
};

/* The data of the states that move him; each has its own. */
struct boss_YellowMove {
    u128 unknown_00;
    u8 pad10[0x0C];
    f32 seconds;            /* 0x1C */
    simd::Vector velocity;  /* 0x20: units per second */
};

struct boss_YellowJump {
    simd::Vector velocity;  /* units per second */
    f32 gravity;            /* 0x10 */
    f32 time;               /* 0x14: seconds left */
};

struct boss_YellowKabuki {
    simd::Vector velocity;
    f32 time;               /* 0x10: seconds left of this step */
};

struct boss_YellowHarite {
    simd::Vector velocity;
    f32 time;               /* 0x10: seconds left */
    simd::Vector seen;      /* 0x20: where the player was one frame before the blow */
    simd::Vector target;    /* 0x30: where the player is at the blow */
    simd::Vector unknown_40;
    simd::Vector end;       /* 0x50: where the blow ends */
    s64 serial;             /* 0x60: of its hits */

    boss_YellowHarite();
};

struct boss_YellowJanet {
    simd::Vector velocity;
    f32 time;               /* 0x10: seconds left */
    u8 pad14[4];
    bool leans;             /* 0x18: the motion of the jump is over, he turns over */
    bool unknown_19;
};

/* The boss. He waits, moves or attacks; what comes next is drawn by his energy and the distance to the player. Every janetBoot
 * seconds he jumps on his perch. A hit there makes him fall, and then the player can drop the lantern on him. */
struct boss_Yellow : boss_bossBase, boss_MonkeyPart, boss_HitListener, boss_PlayerListener {
    f32 lean;               /* 0x130: radians, forward around his x axis */
    boss_Wall *wall;        /* 0x134 */
    boss_FallObjct *lantern; /* 0x138 */
    boss_Giar *gears;       /* 0x13C */
    struct boss_Util_MotionCamera *demoCamera; /* 0x140 */
    boss_Puppet *ball;      /* 0x144: the model obj_yel_tama_m in the first second of the attack janet, else 0 */
    bool showsPalm;         /* 0x148: aims a blow: a hit from the front stops him */
    f32 janetTime;          /* 0x14C: seconds since the last attack janet */
    bool isOnPerch;         /* 0x150: nothing reads these three; stays true if he falls */
    bool unknown_151;       /* false when he falls from the perch, true when he gets up after it */
    s32 unknown_154;        /* 0 */
    f32 damageBlinking;     /* 0x158: see boss_YellowParam, like the others below */
    boss_EnemyManagerYellow *enemyManager; /* 0x15C */
    bool hasBattleCamera;   /* 0x160: false from the beginning of the attack janet until the player is down again */
    f32 yelHPMax;           /* 0x164 */
    f32 jumpGravity;        /* 0x168 */
    f32 jumpTime;           /* 0x16C */
    f32 jumpHight;          /* 0x170 */
    f32 moveTimeMax;        /* 0x174 */
    f32 moveTimeMin;        /* 0x178 */
    f32 moveSpeed;          /* 0x17C */
    f32 hariteWait;         /* 0x180 */
    f32 haritePredict;      /* 0x184 */
    f32 hariteSpeed;        /* 0x188 */
    f32 stepAngle;          /* 0x18C */
    f32 stepSpeed;          /* 0x190 */
    f32 specialAttackDamage; /* 0x194 */
    f32 JanetJumpGravity;   /* 0x198 */
    f32 JanetJumpTime;      /* 0x19C */
    f32 JanetJumpHight;     /* 0x1A0 */
    f32 JanetJumpVelocity;  /* 0x1A4 */
    f32 janetBoot;          /* 0x1A8 */
    f32 hitStopTime;        /* 0x1AC */
    f32 dmgStackLimit;      /* 0x1B0 */
    f32 nockBackRate;       /* 0x1B4 */
    f32 nockBackTime;       /* 0x1B8 */
    boss_Lamp lamp;         /* 0x1C0 */
    boss_DizzyStars stars;  /* 0x470 */

    /* effects; the names without fx_ and _m */
    boss_Effect takeOff;    /* 0x560: bs3_jump1 */
    boss_Effect landing;    /* 0x640: bs3_jump2 */
    boss_Effect falling;    /* 0x720: bs3_jump3, while he falls from the perch */
    boss_Effect unknown_800;
    boss_Effect blow;       /* 0x8E0: bs3_harite1 */
    boss_Effect stamp;      /* 0x9C0: bs3_kabuki */
    boss_Effect smoke;      /* 0xAA0: bs3_kemuri, before the jump to the perch */
    boss_Effect struck;     /* 0xB80: bs3_yarare, the lantern hits him */
    boss_Effect unknown_C60;
    boss_Effect unknown_D40;
    boss_Effect unknown_E20;
    boss_Effect leftShuriken; /* 0xF00: bs3_shuri2 at mark_yel_chichiL */
    boss_Effect rightShuriken; /* 0xFE0 */
    boss_Effect beaten;     /* 0x10C0: bs3_ko */
    boss_CameraShake shake; /* 0x11A0 */

    /* his voice, BOS8400 to BOS8425 */
    boss_Sound voiceJanet;          /* 0x11F0: the picture of the attack janet */
    boss_Sound voiceJanetJump;      /* 0x1270 */
    boss_Sound voiceShooting;       /* 0x12F0 */
    boss_Sound voiceShotAll;        /* 0x1370 */
    boss_Sound voiceAim;            /* 0x13F0 */
    boss_Sound voiceBlow;           /* 0x1470 */
    boss_Sound voiceKabuki;         /* 0x14F0 */
    boss_Sound voiceStep;           /* 0x1570 */
    boss_Sound voiceInterrupted;    /* 0x15F0 */
    boss_Sound voiceFall;           /* 0x1670 */
    boss_Sound voiceStruck;         /* 0x16F0 */
    boss_Sound voiceDownHit;        /* 0x1770 */
    boss_Sound voiceDamage;         /* 0x17F0 */
    boss_Sound voiceWeakPoint;      /* 0x1870 */
    boss_Sound voiceWait0;          /* 0x18F0 */
    boss_Sound voiceWait1;          /* 0x1970 */
    boss_Sound voiceMock0;          /* 0x19F0: the player was hurt */
    boss_Sound voiceMock1;          /* 0x1A70 */
    boss_Sound voiceMock2;          /* 0x1AF0 */
    boss_Sound voiceBegin;          /* 0x1B70: two seconds after the beginning */
    boss_Sound voiceEntrance;       /* 0x1BF0 */
    boss_Sound voiceDown;           /* 0x1C70: lies on the floor */
    boss_Sound unknown_1CF0;
    boss_Sound voiceBeaten;         /* 0x1D70 */
    boss_Sound voiceVictory;        /* 0x1DF0: the player is beaten */
    boss_Sound unknown_1E70;

    /* noises: BOS8500 to BOS8508 and sounds of other files */
    boss_Sound takeOffNoise;        /* 0x1EF0 */
    boss_Sound landingNoise;        /* 0x1F70 */
    boss_Sound blowNoise;           /* 0x1FF0 */
    boss_Sound shotNoise;           /* 0x2070 */
    boss_Sound unknown_20F0;
    boss_Sound unknown_2170;
    boss_Sound fallNoise;           /* 0x21F0 */
    boss_Sound demoNoise;           /* 0x2270 */
    boss_Sound unknown_22F0;
    boss_Sound demoMusic;           /* 0x2370: yel_Ddemo */
    boss_Sound explosion;           /* 0x23F0: COM2_Saru_Missile_Explosion, with the smoke */
    boss_Sound starsNoise;          /* 0x2470: COM2_Saru_PiyoPiyo */
    boss_Sound beatenNoise;         /* 0x24F0: COM2_Landing_M */
    boss_Sound woodNoise;           /* 0x2570: st_obj_wood_bound, he hits the floor or the perch */

    boss_Push push;                 /* 0x25F0 */
    boss_Energy energy;             /* 0x2670: "yelHP" */
    boss_ColorFlash flash;          /* 0x2690 */
    boss_HitReaction reaction;      /* 0x26D0 */
    boss_PlayerEnergy playerEnergy; /* 0x26F0 */
    boss_HitHistory history;        /* 0x2700 */
    void *hitTable;                 /* 0x2990: what DamageReceiver_getReaction needs, found by the name boss3 */
    boss_HitList hits;              /* 0x29A0 */
    boss_ShapeList shapes;          /* 0x2DB0 */
    boss_DemoEvent demoEvent;       /* 0x3240 */
    boss_YellowMove move;           /* 0x32A0 */
    boss_YellowJump jump;           /* 0x32D0 */
    boss_YellowKabuki kabuki;       /* 0x32F0 */
    boss_YellowHarite harite;       /* 0x3310 */
    boss_YellowJanet janet;         /* 0x3380 */

    boss_Yellow();

    virtual ~boss_Yellow() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void interact();
    virtual WorldMatrix getWorldMatrix();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);

    virtual void *getProfile();
    virtual s32 getMonkeyValue04();
    virtual f32 getMonkeyValue08();
    virtual f32 getMonkeyValue0C();
    virtual void onMonkey14();
    virtual s32 getMonkeyValue18();
    virtual void onMonkey1C();
    virtual void onCaught();
    virtual void followNet(u128 key, const WorldMatrix *net);
    virtual void onInterrupt();
    virtual void onPlayerHurt();
    virtual void onPlayerBeaten();
    virtual void onDamage(f32 power);
    virtual void onFlinch();
    virtual void onKnockDown();
};

/* The part iVectorMap of a RopeEntity: up to four vectors under names. */
struct VectorMap {
    struct Entry {
        simd::Octaword name;
        u128 value;
    } entry[4];
    s32 count;              /* 0xC0 */
};

extern "C" {
boss_ManagerYellow *boss_ManagerYellow_create(const simd::Octaword &name);

void boss_YellowTable_construct(boss_YellowTable *self, const char *file);
void boss_EnemyManagerYellow_loadParam(boss_EnemyManagerYellow *self);
void boss_Puppet_setPaused(boss_Puppet *self, bool paused, u32 slot);

void boss_Gimmic_statePushable(boss_Gimmic *self);
void boss_Gimmic_stateReturn(boss_Gimmic *self);
void boss_Gimmic_stateStop(boss_Gimmic *self);
void boss_Wall_stateComeOut(boss_Wall *self);
void boss_Wall_stateGoBack(boss_Wall *self);
void boss_FallObjct_stateFall(boss_FallObjct *self);
void boss_Giar_stateTurn(boss_Giar *self);

void boss_Yellow_loadParam(boss_Yellow *self);
void boss_Yellow_nameEffects(boss_Yellow *self);
void boss_Yellow_stateWait(boss_Yellow *self);
void boss_Yellow_stateMove(boss_Yellow *self);
void boss_Yellow_stateJump(boss_Yellow *self);
void boss_Yellow_stateKabukiStep(boss_Yellow *self);
void boss_Yellow_stateHarite(boss_Yellow *self);
void boss_Yellow_stateJanet(boss_Yellow *self);
void boss_Yellow_stateDamage(boss_Yellow *self);
void boss_Yellow_stateDamage1(boss_Yellow *self);
void boss_Yellow_stateJanetDamage(boss_Yellow *self);
void boss_Yellow_stateDownDamage(boss_Yellow *self);
void boss_Yellow_stateDefeated(boss_Yellow *self);
void boss_Yellow_stateJanetDefeated(boss_Yellow *self);
void boss_Yellow_stateDemo(boss_Yellow *self);
void boss_Yellow_stateWeakPointHit(boss_Yellow *self);
void boss_Yellow_stateCaught(boss_Yellow *self);
void boss_Yellow_chooseNextState(boss_Yellow *self);
u128 boss_Yellow_getDirectionToPlayer(boss_Yellow *self);
void boss_Yellow_aimHarite(boss_Yellow *self);
u128 boss_Yellow_pickJumpTarget(boss_Yellow *self);
bool boss_Yellow_isInArena(boss_Yellow *self);

void RopeEntitySettings_construct(RopeEntitySettings *self);
void VectorMap_set(VectorMap *self, const simd::Octaword *name, u128 value);
void VectorMap_onFull(VectorMap *self);
void *buttonHelp_getInstance(bool release);
}

#endif
