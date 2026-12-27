#ifndef GAME_BOSSES_TOMOUKI_H
#define GAME_BOSSES_TOMOUKI_H

/*
 * Tomouki, the boss of the stage boss6: he sits in a robot on two rollers (boss::TomoukiTestRobo), with a rifle, a shield, a beam
 * from the mouth and missiles from behind the shield. docs/game/bosses.md describes the fight.
 */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/goliac_parts.h"
#include "game/bosses/manager.h"

/* b_TomoukiParam.exdb: the first row for the first fight, the second for a fight again. */
struct boss_TomoukiParam {
    Octaword name;
    f32 MoveSpeed;          /* 0x20 */
    f32 TurnSpeed;          /* 0x24 */
    f32 damageBlinking;     /* 0x28 */
    f32 hpMax;              /* 0x2C */
    f32 missileDownAccelerator;     /* 0x30 */
    f32 missileDownGravity;         /* 0x34 */
    f32 missileRiseAccelerator;     /* 0x38 */
    f32 missileRiseFirstSpeed;      /* 0x3C */
    f32 missileRiseGravity;         /* 0x40 */
};

/* A curve between two points, bent by two more. */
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

/* One of the two rollers. Their speeds move and turn the robot. */
struct boss_TomoukiRoller {
    u128 place;             /* 0x00: from the middle of the robot; 20 units to the side */
    f32 speed;              /* 0x10: units per second */
    u8 pad14[0x20 - 0x14];

    boss_TomoukiRoller() {}
};

/* The nine objects of the scene that make up the robot (parts_armL to parts_shield), a std::vector<SceneryModel *>. */
struct boss_TomoukiParts {
    SceneryModel **first, **last, **limit;

    boss_TomoukiParts();
    ~boss_TomoukiParts() throw();
};

/* States of the robot. The comments give the names in the game. */
enum boss_TomoukiState {
    TOMOUKI_IDLE = 0,       /* "in preparation" */
    TOMOUKI_RUN = 1,        /* "to run": drives about, shoots and fires missiles; it begins with this */
    TOMOUKI_BACK = 2,       /* "backwards": nothing is left of it but the name */
    TOMOUKI_STOP = 3,       /* "to stop": brakes before the beam */
    TOMOUKI_BEAM = 4,       /* "beam" */
    TOMOUKI_CONTROLLED = 5, /* "moved from outside": nothing is left of it but the name */
    TOMOUKI_DAMAGE = 6,     /* "damage": staggers, or falls if the hit came from behind */
    TOMOUKI_EXPLOSION = 7,  /* "explosion at the end": the energy is gone */
    TOMOUKI_MISSILE = 8     /* "single missile": no function begins it */
};

struct boss_Beam;

/* Tomouki in his robot. boss_ManagerTomouki_create makes him. */
struct boss_TomoukiTestRobo : boss_bossBase, boss_HitListener, boss_PlayerListener {
    boss_TomoukiRoller roller[2]; /* 0x130: left, right */
    u128 velocity;          /* 0x170: units per second */
    u128 goal;              /* 0x180: where it drives; a new place at random when it is within 300 */
    SceneryModel *keyModel; /* 0x190: parts_zenmai */
    boss_Spinner key;       /* 0x194: it turns in the back of the robot */
    boss_PaletteFade keyLights; /* 0x1A8 */
    bool looksAtPlayer;     /* 0x1E8: the head follows the player */
    bool isPlayerAside;     /* 0x1E9: the player is more than 72 degrees away from straight ahead */
    bool unknown_1EA;       /* 0x1EA: false during the beam; no function reads it */
    f32 headGoal;           /* 0x1EC: angle of the head about its axis, radians, at most 72 degrees */
    f32 headAngle;          /* 0x1F0: goes to headGoal */
    bool shoots;            /* 0x1F4: a shot of the rifle in the next update */
    bool firesMissile;      /* 0x1F5: a missile in the next update */
    f32 armAngle;           /* 0x1F8: radians; the right arm goes with the head */
    f32 runTime;            /* 0x1FC: seconds in state TOMOUKI_RUN; the beam comes after 25 */
    boss_TomoukiParts bodyParts; /* 0x200 */
    f32 hpMax;              /* 0x20C */
    f32 moveSpeed;          /* 0x210 */
    f32 turnSpeed;          /* 0x214 */
    f32 pushSpeed;          /* 0x218: units per second for each point of power of a hit, 10 */
    f32 pushTime;           /* 0x21C: seconds, 0.5 */
    f32 damageBlinking;     /* 0x220: seconds after a fall, from standing up on, in which every hit counts */

    /* L and R: at the left and the right roller or booster */
    boss_Effect sparksL, sparksR;   /* 0x230 */
    boss_Effect smokeL, smokeR;     /* 0x3F0 */
    boss_Effect boosterL, boosterR; /* 0x5B0 */
    boss_Effect barrier;            /* 0x770: around it during the beam */
    boss_Effect smallExplosion;     /* 0x850: at random places below 25 percent of the energy */
    boss_Effect fall;               /* 0x930 */
    boss_Effect weakHit;            /* 0xA10: at the key, when it falls */
    boss_CameraShake shake;         /* 0xAF0 */

    /* voices; the number of the sound is in the comment */
    boss_Sound voiceShot;           /* 0xB40: BOS9100 */
    boss_Sound voiceBurst;          /* 0xBC0: BOS9101: missiles */
    boss_Sound voiceBeam;           /* 0xC40: BOS9102 */
    boss_Sound voice9103;           /* 0xCC0 */
    boss_Sound voice9105;           /* 0xD40 */
    boss_Sound voice9106;           /* 0xDC0 */
    boss_Sound voiceHurt1;          /* 0xE40: BOS9110 */
    boss_Sound voiceHurt2;          /* 0xEC0: BOS9111 */
    boss_Sound voiceHurt3;          /* 0xF40: BOS9114 */
    boss_Sound voiceHurt4;          /* 0xFC0: BOS9115 */
    boss_Sound voice9120;           /* 0x1040 */
    boss_Sound voiceTaunt;          /* 0x10C0: BOS9122: sometimes while it drives */
    boss_Sound voiceEntrance;       /* 0x1140: BOS9124 */
    boss_Sound voice9126;           /* 0x11C0 */
    boss_Sound voiceVictory;        /* 0x1240: BOS9131: the player is beaten */
    boss_Sound voice9133;           /* 0x12C0 */
    boss_Sound rifleSound;          /* 0x1340: BOS9200 */
    boss_Sound burstSound1;         /* 0x13C0: BOS9201 */
    boss_Sound burstSound2;         /* 0x1440: BOS9202 */
    boss_Sound sound9203;           /* 0x14C0: the missile has one of its own */
    boss_Sound beamSound;           /* 0x1540: BOS9204 */
    boss_Sound startSound1;         /* 0x15C0: BOS9205 */
    boss_Sound startSound2;         /* 0x1640: BOS9206 */
    boss_Sound brakeSound;          /* 0x16C0: BOS9207 */
    boss_Sound hurtSound;           /* 0x1740: BOS9208 */
    boss_Sound sound9209;           /* 0x17C0 */
    boss_Sound fallSound;           /* 0x1840: BOS9210 */
    boss_Sound standUpSound;        /* 0x18C0: BOS9211 */
    boss_Sound noDamageSound;       /* 0x1940: COM3_NonDamageL */
    boss_Sound explosionSound1;     /* 0x19C0: COM3_Explosion */
    boss_Sound explosionSound2;     /* 0x1A40: ZAKO_Explosion2 */

    boss_Energy energy;     /* 0x1AC0: tomoukiHP */
    boss_ColorFlash flash;  /* 0x1AE0 */
    boss_Push push;         /* 0x1B20: after a hit it slides away */
    boss_HitHistory hits;   /* 0x1BA0 */
    void *resistances;      /* 0x1E30: how the kinds of hits work on it; not used here */
    boss_HitList hitList;   /* 0x1E40: not used, interact hits the player itself */
    boss_HitReaction reaction; /* 0x2250 */
    boss_PlayerEnergy playerEnergy; /* 0x2270 */
    s32 burstPhase;         /* 0x2274: 0 before six missiles, 1 while they leave */
    s32 shotFrames;         /* 0x2278: since the last shot of the rifle */
    s32 burstFrames;        /* 0x227C: since the last missile */
    s32 burstMissiles;      /* 0x2280: how many have left, up to 6 */
    s32 beamLoops;          /* 0x2284: how often the motion of the beam has run */
    s32 beamLoopLimit;      /* 0x2288: 2, below 66 percent of the energy 3, below 33 percent 4 */
    boss_Beam *beam;        /* 0x228C */
    u128 hitFrom;           /* 0x2290: the direction against the last hit */
    u8 pad22A0[0x10];

    boss_TomoukiTestRobo();
    virtual ~boss_TomoukiTestRobo() throw();
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void interact();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);

    virtual void onInterrupt();
    virtual void onPlayerBeaten();
    virtual void onDamage(f32 power);
    virtual void onFlinch();
    virtual void onKnockDown();
};

/* sizeof is 0x22B0. */

enum boss_MissileTomoukiState {
    MISSILE_IDLE = 0,       /* "in preparation"; the others have no names */
    MISSILE_RISE = 2,
    MISSILE_FALL = 3,
    MISSILE_EXPLODE = 4
};

/* The missile that the robot fires over its shield: it flies up, comes down near the player and shows with two marks where. */
struct boss_MissileTomouki : boss_bossBase {
    u128 unknown_130;       /* 0x130: speed at the beginning, about Y; not used */
    u128 unknown_140;       /* 0x140: acceleration about Y; not used */
    s64 serial;             /* 0x150: number of its hit */
    SceneryModel *innerMark; /* 0x158: fx_bs6_shoujun1_m on the floor, turns to the left */
    SceneryModel *outerMark; /* 0x15C: fx_bs6_shoujun2_m, becomes smaller until the missile is there */
    f32 markSize;           /* 0x160: 8 to 4 */
    f32 markAngle;          /* 0x164: radians */
    f32 unknown_168;        /* 0x168: 1 */
    boss_Curve curve;       /* 0x170: first the way up, then the way down */
    u128 target;            /* 0x220: on the floor */
    f32 unknown_230;
    f32 speed;              /* 0x234: a hundredth of it is the way in one frame, in units (probably) */
    f32 acceleration;       /* 0x238: per second */
    s32 unknown_23C;
    f32 riseGravity;        /* 0x240 */
    f32 riseFirstSpeed;     /* 0x244 */
    f32 riseAccelerator;    /* 0x248 */
    f32 downGravity;        /* 0x24C */
    f32 downAccelerator;    /* 0x250 */
    boss_Effect jet;        /* 0x260 */
    boss_Effect explosion;  /* 0x340 */
    boss_Sound explosionSound; /* 0x420: BOS9203 */
    boss_HitList hitList;   /* 0x4A0 */

    boss_MissileTomouki(u128 position, u128 towards);
    virtual ~boss_MissileTomouki() throw() {}
    virtual void interact();
    virtual WorldMatrix getWorldMatrix();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0x8B0. */

enum boss_BeamState {
    BEAM_IDLE = 0,          /* "in preparation" */
    BEAM_FIRE = 1           /* "to fire" */
};

/* The beam from the mouth of the robot. The robot moves it on to its next step when its own motion is over. */
struct boss_Beam : boss_bossBase {
    f32 length;             /* 0x124: units, up to the first wall */
    f32 radius;             /* 0x128: units; 1, and thinner at the end */
    void *skeleton;         /* 0x12C: of the robot */
    const char *node;       /* 0x130: mark_mouth */
    Entity *owner;          /* 0x134 */
    s64 serial;             /* 0x138: a new number after each hit */
    boss_Effect muzzle;     /* 0x140 */
    boss_Effect tip;        /* 0x220: at the end, as long as it is in the air */
    boss_Effect flash;      /* 0x300 */
    boss_Effect impact;     /* 0x3E0: at the wall */
    boss_Effect struck;     /* 0x4C0: at the player */
    bool meetsWall;         /* 0x5A0 */

    boss_Beam(void *skeleton, const char *node, Entity *owner);
    virtual ~boss_Beam() throw() {}
    virtual void interact();
    virtual WorldMatrix getWorldMatrix();
    virtual void doUpdate();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0x5B0. */

/* The manager of the stage boss6. */
struct boss_ManagerTomouki : boss_Manager {
    boss_TomoukiTestRobo *boss; /* 0x5C */

    boss_ManagerTomouki(const Octaword &name) : boss_Manager(name) {}
    virtual ~boss_ManagerTomouki() throw() {}
};

/* sizeof is 0x60. */

/* matching device: these constructors write through the owner. */
inline boss_Spinner::boss_Spinner(boss_TomoukiTestRobo *owner)
{
    owner->key.state = 0;
    owner->key.angle = 0.0f;
    owner->key.scale = 1.0f;
    owner->key.pulse = 0.0f;
    owner->key.time = 0.0f;
}

inline boss_Energy::boss_Energy(boss_TomoukiTestRobo *owner)
{
    f32 zero = 0.0f;
    owner->energy.energy = zero;
    owner->energy.full = zero;
    owner->energy.before = zero;
    owner->energy.isKept = false;
    owner->energy.name = 0;
}

inline boss_ColorFlash::boss_ColorFlash(boss_TomoukiTestRobo *owner)
{
    (s128 &)owner->flash.color = 0;
    owner->flash.colors = 0;
    owner->flash.loops = 1;
    owner->flash.strength = 1.0f;
    owner->flash.rate = 1.0f;
    owner->flash.index = 0;
    owner->flash.tick = 0;
    owner->flash.skeleton = 0;
}

extern "C" {
/* The function of each state; doUpdate calls it in each frame. */
void boss_TomoukiTestRobo_stateRun(boss_TomoukiTestRobo *self);
void boss_TomoukiTestRobo_stateStop(boss_TomoukiTestRobo *self);
void boss_TomoukiTestRobo_stateBeam(boss_TomoukiTestRobo *self);
void boss_TomoukiTestRobo_stateDamage(boss_TomoukiTestRobo *self);
void boss_TomoukiTestRobo_stateExplosion(boss_TomoukiTestRobo *self);
void boss_MissileTomouki_stateRise(boss_MissileTomouki *self);
void boss_MissileTomouki_stateFall(boss_MissileTomouki *self);
void boss_MissileTomouki_stateExplode(boss_MissileTomouki *self);
void boss_Beam_stateFire(boss_Beam *self);

/* Gives the effects and sounds their names and places. */
void boss_TomoukiTestRobo_initEffects(boss_TomoukiTestRobo *self);

boss_ManagerTomouki *boss_ManagerTomouki_create(const Octaword &name);
}

#endif
