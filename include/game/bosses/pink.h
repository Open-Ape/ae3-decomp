#ifndef GAME_BOSSES_PINK_H
#define GAME_BOSSES_PINK_H

/*
 * The fight against the pink boss (stage a_boss4) and everything that belongs to it.
 *
 * Two fields of the base class say whether the boss can be hit: unknown_7B (false: hits have no effect) and cooldown (the same
 * for some seconds). Lengths are units of the stage, where 20 is about the height of the boss; times are seconds.
 *
 *   boss_ManagerPink       creates the lights, the boss and the music of the stage
 *   boss_Pink              the boss: dances in the first half, attacks in the second
 *     boss_ElectricBall    one of the six shots of the electric attack
 *     boss_LaserPink       the ray of the laser attack
 *     boss_ThrowObjectPink a pillar that the boss throws and that jumps around
 *     boss_Drag            throws the player off the stage at the end of the song (struct in game/entity/boss_Drag.h)
 *     boss_DemoProxy       plays the demo after the fight
 *     boss_GimmickManager  the stage:
 *       boss_Pillar        four pillars that rise for the throwing
 *       boss_Curtain       the curtain that opens at the start
 *       boss_BGMCtrl       the song, which is also the clock of the fight
 *       boss_LightCtrl     bright lights for the first half, dark ones for the second
 *       boss_EnemyManagerPink  four enemies that dance beside the boss
 */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/boss_base.h"
#include "game/entity/boss_Drag.h"
#include "game/entity/boss_Manager.h"
#include "game/entity/boss_Util_MotionCamera.h"

/* What the helpers of all bosses do (original file common). */

struct boss_Effect;
struct boss_Sound;
struct boss_HitQueue;
struct boss_HitHistory;
struct boss_Aura;
struct boss_DamageReaction;
struct boss_HealthBar;
struct boss_PlayerWatch;
struct boss_CameraHold;
struct boss_StagePoints;

/* A running effect. The number says whether it is still the same one. */
struct boss_EffectHandle {
    s16 slot;
    s16 serial;
} __attribute__((packed));

/* An effect of the effect system, as far as this file writes to it. */
struct boss_RunningEffect {
    u8 pad00[0x30];
    u128 position;          /* 0x30 */
};

extern "C" {
void boss_Effect_construct(boss_Effect *self) throw();      /* constructs an effect */
void boss_Sound_construct(boss_Sound *self) throw();       /* constructs a sound */
void boss_Effect_destruct(boss_Effect *self) throw();      /* destructs an effect */
void boss_Sound_destruct(boss_Sound *self) throw();       /* destructs a sound */
void boss_Lamp_construct(boss_Aura *self) throw();        /* constructs the lamp and its three effects */
void boss_HitHistory_construct(boss_HitHistory *self) throw();  /* constructs eight empty hits */
void boss_HitReaction_construct(boss_DamageReaction *self) throw(); /* constructs it, all reactions off */
void boss_PlayerEnergy_construct(boss_PlayerWatch *self) throw(); /* remembers the health of the player */
void boss_DemoEvent_construct(boss_CameraHold *self) throw();  /* constructs it */
void boss_HitList_construct(boss_HitQueue *self) throw();    /* constructs an empty queue */
void boss_VectorFade_construct(boss_Part *self) throw();        /* constructs a boss_Slide */
void std_vector_Octaword_construct(void *self, const void *allocator) throw();
void std_vector_Vector_construct(void *self, const void *allocator) throw();
void std_allocator_Octaword_destruct(void *allocator);
void std_allocator_Vector_destruct(void *allocator);
}

/* What boss_Effect and boss_Sound have in common: both are started and stopped the same way. */
struct boss_Cue {
    void (**table)(boss_Cue *self); /* 0x00: start, 0x04: stop */
    char mark[0x20];        /* 0x04: the point of the model where it is, "mark_pnk_center" */
    WorldMatrix *offset;    /* 0x24 */
    f32 delay;              /* 0x28: seconds until it starts; 0 if nothing waits */
    Entity *owner;          /* 0x2C */
};

/* An effect that belongs to an object: made once with its name, then started and stopped as often as needed. */
struct boss_Effect : boss_Cue {
    u8 pad30[0x39 - 0x30];
    bool endsWithOwner;     /* 0x39: boss_Attachment_setStopsWithIt sets it */
    u8 pad3A[0x40 - 0x3A];
    simd::Octaword name;    /* 0x40 */
    u128 position;          /* 0x60: boss_Effect_setPosition sets it */
    u128 direction;         /* 0x70: boss_Effect_setDirection sets it */
    u8 pad80[0xD0 - 0x80];
    boss_EffectHandle handle; /* 0xD0 */
    s32 flags;              /* 0xD4 */
    u8 padD8[0xE0 - 0xD8];

    boss_Effect() { boss_Effect_construct(this); }
};

/* A sound that belongs to an object. */
struct boss_Sound : boss_Cue {
    u8 pad30[0x40 - 0x30];
    simd::Octaword name;    /* 0x40 */
    u8 pad60[0x70 - 0x60];
    s32 id;                 /* 0x70: the sound that plays */
    f32 volume;             /* 0x74 */
    bool started;           /* 0x78 */
    bool positional;        /* 0x79: comes from the place of the owner; otherwise equally loud everywhere */
    bool voice;             /* 0x7A: only one voice at a time, a second one is not played ... */
    bool interrupts;        /* 0x7B: ... unless this is set, then it ends the one before */
    bool repeats;           /* 0x7C */
    u8 pad7D[3];

    boss_Sound() { boss_Sound_construct(this); }
};

/* Hits that are carried out in the next call of boss_HitList_deliver, all of one object. */
struct boss_HitQueue {
    s32 count;
    bool hasHit;            /* 0x04: one of the last hits met something */
    u8 pad05[0x10 - 0x05];
    u8 entries[8][0x80];

    boss_HitQueue() { boss_HitList_construct(this); }
};

/* The last eight hits that the boss took: the same blow touches it in several frames, but counts once. */
struct boss_HitHistory {
    Hit hits[8];
    s32 next;               /* 0x280: the place for the next hit */
    u8 pad284[0x290 - 0x284];
};

/* The lamp on the head: blue, yellow below two thirds of the health, red below one third. */
struct boss_Aura {
    s32 color;              /* 0: blue, 1: yellow, 2: red */
    s32 unknown_04;
    PuppetModel *model;     /* 0x08 */
    bool ended;             /* 0x0C */
    u8 pad0D[3];
    boss_Effect red, yellow, blue;
};

/* Turns the power of a hit into calls of the seven functions of the damage part (boss_Pink::damagePart). */
struct boss_DamageReaction {
    const void *table;
    bool flashes;           /* 0x04: these seven are set by a hit and cleared by the next update */
    bool stops;             /* power of 5 up to 14 */
    bool unknown_06;
    bool cries;             /* every hit while allowed is set */
    bool unknown_08;
    bool staggers;          /* power of 5 or more */
    bool falls;             /* power of 14 or more */
    bool allowed;           /* 0x0B: without it a hit only makes the model flash; boss_HitReaction_setFlinches sets it */
    bool addsUp;            /* 0x0C: hits within half a second add up in sum, 10 makes it fall; boss_HitReaction_setAddsUp sets it */
    u8 pad0D[3];
    f32 sum;                /* 0x10 */
    f32 power;              /* 0x14: of the last hit */
    f32 unknown_18;
    f32 sumTime;            /* 0x1C: seconds until sum is forgotten */
};

/* The health of the boss. The game keeps the value under a name, so that it survives a restart. */
struct boss_HealthBar {
    const void *table;
    f32 value;              /* 0x04 */
    f32 before;             /* 0x08: value at the start of the frame; the hits of one frame are all subtracted from it */
    f32 maximum;            /* 0x0C */
    const char *name;       /* 0x10: "pinkHP" */
    bool saved;             /* 0x14 */
    u8 pad15[0x20 - 0x15];
};

/* Calls the two functions of boss_Pink::playerPart when the health of the player goes down. */
struct boss_PlayerWatch {
    f32 health;
    u8 pad04[0x20 - 0x04];
};

/* Takes over the camera for a while. */
struct boss_CameraHold {
    const void *table;
    u8 pad04[0x51 - 0x04];
    bool unknown_51;
    bool active;            /* 0x52 */
    u8 pad53[0x60 - 0x53];
};

/* Moves a point in a straight line to a goal. */
struct boss_Slide : boss_Part {
    u8 pad04[0x10 - 0x04];
    u128 start;             /* 0x10 */
    f32 duration;           /* 0x20: seconds */
    u8 pad24[0x30 - 0x24];
    u128 goal;              /* 0x30 */
    u128 velocity;          /* 0x40: per second */
};

/* A list of colors that the model runs through after a hit. */
struct boss_ColorFlash {
    const void *table;
    u8 pad04[0x10 - 0x04];
    u128 color;             /* 0x10 */
    const void *keys;       /* 0x20: the colors with their times; 0 if it does not flash */
    s32 loops;              /* 0x24 */
    f32 strength;           /* 0x28 */
    f32 rate;               /* 0x2C */
    s32 index;              /* 0x30 */
    s32 tick;               /* 0x34 */
    void *skeleton;         /* 0x38 */
    u8 pad3C[0x40 - 0x3C];
};

/* A number that moves to a goal at constant speed. */
struct boss_Fade {
    const void *table;
    f32 value;
    f32 duration;           /* seconds left */
    f32 goal;
    f32 rate;               /* per second */

    void set(f32 now, f32 seconds)
    {
        value = now;
        duration = seconds;
    }
};

/* A named point of the stage, as the visitor below gets it. */
struct StagePoint {
    simd::Octaword name;
    u128 position;          /* 0x20 */
};

struct OctawordVector {
    simd::Octaword *start, *finish, *limit;
};
struct Quadword {
    s128 value;
};
struct QuadwordVector {
    Quadword *start, *finish, *limit;
};

/* Collects the names and positions of all points whose name begins with a prefix. PlaceholderTable_visit(points of the stage, this)
 * calls visit for each point. */
struct boss_StagePoints {
    const void *table;
    char prefix[0x10];      /* 0x04 */
    OctawordVector names;   /* 0x14 */
    QuadwordVector positions; /* 0x20 */
};

/* The same for the four places of the pillars (hashira_...). */
struct boss_PillarPoints {
    const void *table;
    u8 pad04[0x10 - 0x04];
    u128 position[4];
    s32 count;              /* 0x50 */
};

/* One motion of a model under a short name. */
struct boss_Motion {
    const char *name;       /* "WAIT" */
    const char *resource;   /* "bos_pnk2_taiki1_m" */
    const char *next;       /* the motion that follows; 0 for none */
    bool loops;             /* always the opposite of next, except for the ones that stop at the end */
};

/* One row of b_PinkParam.exdb (Exdbb_PinkParam). Row 1 is for the modes in which a boss is
 * fought again (boss_isRematch), row 0 for the story. */
struct PinkParam {
    simd::Octaword name;
    f32 objectBoundRandom;      /* 0x20: Object_baundRandom */
    f32 objectGravity;          /* 0x24: Object_gravity, length per second^2 */
    f32 objectInitialZSpeed;    /* 0x28: Object_initilalZVel */
    f32 counterTraceAngle;      /* 0x2C: Pink_CounterTraceAngle */
    f32 elecWarpDistance;       /* 0x30: Pink_ElecWarpDistance */
    f32 maxHealth;              /* 0x34: Pink_hpMax */
    f32 damageBlinking;         /* 0x38: seconds */
    f32 quickTraceSpeed;        /* 0x3C: pink_QuickTraceSpeed */
    f32 quickTraceTime;         /* 0x40: pink_QuickTraceTime */
    f32 traceSpeed;             /* 0x44: pink_TraceSpeed */
    f32 traceTime;              /* 0x48: pink_TraceTime */
    f32 specialAttackInterval;  /* 0x4C: seconds */
};

/* The states of the boss; the names in the comments are the ones of the game (boss_Pink_stateNames). */
enum boss_PinkState {
    PINK_READY = 0,             /* junbichuu: does nothing */
    PINK_DANCE = 1,             /* dance */
    PINK_HEART_BEAM = 2,        /* heart beam: never used */
    PINK_WARP = 3,              /* warp */
    PINK_GENIE_DANCE = 4,       /* majin dance 0: dances for the genie of the player */
    PINK_GENIE_DANCE_1 = 5,     /* majin dance 1: never used */
    PINK_WAIT_TRANSFORM = 6,    /* henshin machi */
    PINK_CHASE = 7,             /* kousoku tsuiseki, fast chase */
    PINK_THROW = 8,             /* object nage */
    PINK_ELECTRIC = 9,          /* dengeki kougeki */
    PINK_LASER = 10,            /* laser */
    PINK_DAMAGE = 11,           /* damage */
    PINK_DAMAGE_2 = 12,         /* damage 2 */
    PINK_DEFEATED = 13,         /* getchu sare: the health is below 0, the player can catch it */
    PINK_START = 14,            /* kaishi */
    PINK_TRANSFORM = 15,        /* henshin 1 */
    PINK_ENDING = 16,           /* shuuryou demo: the song is over */
    PINK_CAUGHT = 17            /* getchu chuu */
};

/* The two faces of the model. */
enum boss_PinkFace {
    PINK_FACE_SWEET = 0,        /* pink1_ */
    PINK_FACE_ANGRY = 1,        /* pink2_ */
    PINK_FACE_SWEET_ANGRY_HAIR = 2  /* pink1_ with the hair of pink2_; never used */
};

/* The effects of the boss (fx_bs4_...). */
struct boss_PinkEffects {
    boss_Effect transform;      /* metamo */
    boss_Effect transform2;     /* metamo2 */
    boss_Effect magicCircle;    /* metamo3: during transformation, laser and throwing */
    boss_Effect fingerLeft;     /* laser5 at mark_pnk_fingerL */
    boss_Effect fingerRight;    /* laser5 at mark_pnk_fingerR */
    boss_Effect damage;         /* yarare */
    boss_Effect defeat;         /* ko */
    boss_Effect vanish;         /* warp1 */
    boss_Effect appear;         /* warp2 */
    boss_Effect power;          /* power */

    inline __attribute__((always_inline)) boss_PinkEffects() {}
};

/* The voices (bpnk_vo_...) and the other sounds of the boss. The names are the ones of the game. */
struct boss_PinkSounds {
    boss_Sound fun, nfu, chu, ahn, yeh;
    boss_Sound kya, ittai, iyahn;
    boss_Sound mataatode, ueen, dancing, konoboke, soryaa, fun2, gora, goraa, kuchipaku, kotchizya, odorega, daryaa,
        ikinone;
    boss_Sound gya, ita, uwa, yamenka;
    boss_Sound hitonoyume, zyama, kakatte, itekomasu, washino, gahaha, kikannwa, odoruka, gyaaa, kecchaku;
    boss_Sound heartbeamShot;   /* bpnk_heartbeam_shot */
    boss_Sound vanish, appear;  /* bpnk_telepo_vanish, bpnk_telepo_appear */
    boss_Sound barrierAppear, barrierVanish;
    boss_Sound laserCharge, laserShot, laserEnd;    /* bpnk_laser_pre, _shot, _end */
    boss_Sound electricCharge, electricShot;        /* bpnk_telepo_pre, _shot */
    boss_Sound pillarFly, pillarBounce, pillarBreak, pillarReset;   /* bpnk_obj_... */
    boss_Sound bodyAttack;
    boss_Sound cheer, booing;
    boss_Sound transformSpark;  /* COM2_PC_Damage_Electric */
    boss_Sound spiritRelease;   /* COM3_KF_Spilit_Release */
    boss_Sound stunned;         /* COM2_Saru_PiyoPiyo: stopped at the end, but never started */
    boss_Sound electricAttack;  /* ZAKO_buta_attack */

    inline __attribute__((always_inline)) boss_PinkSounds() {}
};

struct boss_GimmickManager;
struct boss_LaserPink;

/* The pink boss (boss::Pink). boss_ManagerPink creates it. */
struct boss_Pink : boss_bossBase {
    const void *monkeyPart;     /* 0x124: what query("monkey") returns: the boss as a monkey that can be caught */
    const void *damagePart;     /* 0x128: the functions that reaction calls */
    const void *playerPart;     /* 0x12C: the functions that playerWatch calls */
    simd::Vector unknown_130;   /* set to 0 in most states, never read here */
    f32 chaseSpeed;             /* 0x140: per second */
    bool shielded;              /* 0x144: the barrier is on: hits are thrown back and what comes close is hit */
    bool transformed;           /* 0x145: second half of the fight */
    u8 pad146[2];
    f32 songTime;               /* 0x148: seconds of the song; decides the phase of the fight */
    bool hasHitPlayer;          /* 0x14C: the chase is over */
    bool showsMonkey;           /* 0x14D: reports its place as the monkey ape_bs4_00, for the radar (probably) */
    u8 pad14E[2];
    boss_Aura aura;             /* 0x150 */
    boss_LaserPink *laser;      /* 0x400: only during the laser attack */
    boss_GimmickManager *gimmicks; /* 0x404 */
    u8 pad408[8];
    boss_CameraHold cameraHold; /* 0x410 */
    boss_Util_MotionCamera *camera; /* 0x470: the camera of the laser and of the transformation */
    u8 pad474[0x480 - 0x474];
    Hit touchHit;               /* 0x480: what the barrier does to others: power 20 */
    boss_StagePoints standPoints; /* 0x4D0: pink_stand...: where the boss can dance */
    boss_EffectHandle barrier;  /* 0x4FC */
    boss_PinkEffects effects;   /* 0x500 */
    boss_PinkSounds sounds;     /* 0xDC0 */
    boss_HealthBar health;      /* 0x29C0 */
    boss_Slide slide;           /* 0x29E0 */
    boss_ColorFlash flash;      /* 0x2A30 */
    boss_Fade opacity;          /* 0x2A70: 0 while it warps, otherwise 1 */
    boss_Fade height;           /* 0x2A84: the model hovers this high above origin */
    s32 unknown_2A98;
    f32 unknown_2A9C;
    s32 unknown_2AA0;
    f32 unknown_2AA4;
    f32 counterTraceAngle;      /* 0x2AA8: these five come from b_PinkParam.exdb */
    f32 elecWarpDistance;       /* 0x2AAC */
    f32 maxHealth;              /* 0x2AB0 */
    f32 damageBlinking;         /* 0x2AB4 */
    f32 specialAttackInterval;  /* 0x2AB8 */
    f32 specialAttackTime;      /* 0x2ABC: seconds since the last throwing, counted in the second half */
    u8 pad2AC0[0x2AD0 - 0x2AC0];
    boss_HitHistory hitHistory; /* 0x2AD0 */
    void *resistances;          /* 0x2D60: the row boss4 of a table by the kind of the hit */
    boss_DamageReaction reaction; /* 0x2D64 */
    boss_PlayerWatch playerWatch; /* 0x2D84 */
    u8 pad2DA4[0x2DCC - 0x2DA4];
    s32 volleysLeft;            /* 0x2DCC: of the electric attack */
    simd::Vector warpGoal;      /* 0x2DD0 */

    boss_Pink();
};

/* sizeof is 0x2DE0. */

/* The manager of the stage of the pink boss (boss::Manager of the boss name pink). */
struct boss_ManagerPink : boss_Manager {
    u8 pad5C[8];
    boss_Pink *boss;            /* 0x64 */
    boss_StagePoints standPoints; /* 0x68 */

    boss_ManagerPink();
};

/* sizeof is 0xA0. */

enum boss_PillarState {
    PILLAR_READY = 0,
    PILLAR_RISE = 1,            /* joushou */
    PILLAR_SINK = 2             /* kakou */
};

/* One of the four pillars behind the boss (a_boss4_a_hasira). It rises before the boss throws the ThrowObjects. */
struct boss_Pillar : boss_bossBase {
    simd::Vector home;          /* 0x130: a point hashira_... of the stage */
    f32 acceleration;           /* 0x140: per second^2 */
    f32 speed;                  /* 0x144: per second */
    f32 height;                 /* 0x148: above home */
    f32 duration;               /* 0x14C: seconds of one movement */

    boss_Pillar();
    virtual void doUpdate();
    virtual const char *getStateName();
    virtual ~boss_Pillar() throw();
};

enum boss_CurtainState {
    CURTAIN_READY = 0,
    CURTAIN_OPEN = 1,           /* akeru */
    CURTAIN_CLOSE = 2           /* shimeru */
};

/* The curtain of the stage (a_boss4_a_curtain). */
struct boss_Curtain : boss_bossBase {
    boss_Curtain();
    virtual void doUpdate();
    virtual const char *getStateName();
    virtual ~boss_Curtain() throw();
};

/* The song of the stage (pink_song). It stops while the game is paused. */
struct boss_BGMCtrl : boss_bossBase {
    s32 track;                  /* 0x124: always 0 */
    bool stopped;               /* 0x128 */
    bool playing;               /* 0x129 */
    bool drawnSinceUpdate;      /* 0x12A: set by preDraw, cleared by update; still set means that the game is paused */
    bool ownsSong;              /* 0x12B */
    f32 volume;                 /* 0x12C: 0 to 100, but nothing reads it */
    f32 volumeGoal;             /* 0x130 */
    f32 fadeTime;               /* 0x134: seconds until volume is volumeGoal */
    f32 fadeRate;               /* 0x138: per second */
    f32 time;                   /* 0x13C: seconds since the song began */

    boss_BGMCtrl();
};

/* A light of the scene that boss_LightCtrl changes. */
struct boss_StageLight {
    s32 group;                  /* 0x00: 0 for the bright ones, 1 for the dark ones */
    s32 unknown_04;
    s32 light;                  /* 0x08: its number in the scene */
    s32 unknown_0C;
    simd::Vector color;         /* 0x10: as it was when the stage was loaded */
    simd::Vector secondColor;   /* 0x20 */
};

enum boss_LightCtrlState {
    LIGHTS_READY = 0,
    LIGHTS_SWITCH_TO_DARK = 1,  /* one after the other, 20 frames each */
    LIGHTS_DARK = 2,
    LIGHTS_SWITCH_TO_BRIGHT = 3, /* never used */
    LIGHTS_BRIGHT = 4,
    LIGHTS_FADE_TO_BRIGHT = 5,  /* both together in 2 seconds */
    LIGHTS_FADE_TO_DARK = 6     /* never used */
};

/* Changes between the bright and the dark lights of the stage. */
struct boss_LightCtrl : boss_bossBase {
    boss_StageLight lights[16]; /* 0x130: the first nine are used */
    f32 brightness[2];          /* 0x430: 0 to 1 for the two groups */
    f32 count;                  /* 0x438: 9 */

    boss_LightCtrl();
    virtual void doUpdate();
    virtual const char *getStateName();
    virtual ~boss_LightCtrl() throw();
};

/* Lets an enemy begin its dance again when the motion is over. The models of the four enemies call it. */
struct boss_EnemyDance {
    const void *table;
    u8 pad04[0x10 - 0x04];
    simd::Octaword motion;      /* 0x10 */
};

/* The part "enemy" of an enemy. The functions are named after what this file uses them for. */
struct EnemyPart {
    virtual void unknown_00();
    virtual void unknown_04();
    virtual void unknown_08();
    virtual void unknown_0C();
    virtual void unknown_10();
    virtual void unknown_14();
    virtual void unknown_18();
    virtual void start();
    virtual void remove(s32 now);   /* 0x20 */
    virtual void setDancing(s32 on); /* 0x24: a dancing enemy does not attack */
    virtual s32 isDancing();        /* 0x28: only the low byte counts */
    virtual PuppetModel *getModel(); /* 0x2C */
};

/* The four enemies zako0 to zako3 that dance beside the boss. One that the player comes close to begins to fight; for a
 * dead one another jumps onto the stage after five seconds. */
struct boss_EnemyManagerPink : boss_bossBase {
    Entity *enemies[4];         /* 0x124 */
    f32 missingTime[4];         /* 0x134: seconds since an enemy is gone */
    u8 pad144[0x150 - 0x144];
    boss_EnemyDance dance;      /* 0x150: the present dance; a new one every three seconds */
    f32 danceTime;              /* 0x180: seconds */

    boss_EnemyManagerPink();
    virtual void doUpdate();
    virtual const char *getStateName();
    virtual ~boss_EnemyManagerPink() throw();
};

enum boss_GimmickManagerState {
    GIMMICKS_READY = 0,
    GIMMICKS_START = 1,         /* start */
    GIMMICKS_BREAK = 2,         /* chuukan de hakai: the boss transforms */
    GIMMICKS_SECOND_HALF_END = 3, /* kouhan shuuryou */
    GIMMICKS_GAME_END = 4,      /* game shuuryou: never used */
    GIMMICKS_SINK_PILLARS = 5,  /* after the throwing; has no name in the game */
    GIMMICKS_STOP_SONG = 6      /* the player is defeated; has no name in the game */
};

/* The stage of the pink boss. boss_Pink creates it and sets its states. */
struct boss_GimmickManager : boss_bossBase {
    boss_Pillar *pillars[4];    /* 0x124 */
    boss_Curtain *curtain;      /* 0x134 */
    boss_BGMCtrl *music;        /* 0x138 */
    boss_LightCtrl *lights;     /* 0x13C */
    boss_EnemyManagerPink *enemies; /* 0x140 */
    u8 pad144[0x150 - 0x144];
    boss_Sound pillarsRise;     /* 0x150: bpnk_obj_fly */
    boss_Sound pillarsReset;    /* 0x1D0: bpnk_obj_reset; never started here */

    boss_GimmickManager();
};

/* One of the six shots of the electric attack. It flies straight on until it meets a wall. */
struct boss_ElectricBall : boss_bossBase {
    f32 speed;                  /* 0x124: per second */
    f32 radius;                 /* 0x128 */
    boss_EffectHandle effect;   /* 0x12C: fx_bs4_dengeki_m */
    boss_Pink *boss;            /* 0x130 */
    s64 serial;                 /* 0x138: of its hit */
    boss_HitQueue hits;         /* 0x140 */
    boss_Effect unusedEffect;   /* 0x550 */

    boss_ElectricBall();
};

enum boss_ThrowObjectState {
    THROWN_READY = 0,
    THROWN_BOUNCE = 1,          /* rakkachuu */
    THROWN_DROP = 2,            /* never used */
    THROWN_FALL = 3,            /* never used */
    THROWN_RISE = 4
};

/* A pillar that the boss has thrown. Four of them bounce over the stage for five seconds and then rise to the sky. */
struct boss_ThrowObjectPink : boss_bossBase {
    simd::Vector velocity;      /* 0x130: per second */
    u8 pad140[0x160 - 0x140];
    bool falls;                 /* 0x160: set by the state THROWN_FALL */
    u8 pad161[3];
    boss_Pink *boss;            /* 0x164 */
    f32 riseAcceleration;       /* 0x168: per second^2 */
    f32 riseSpeed;              /* 0x16C */
    f32 riseHeight;             /* 0x170 */
    u8 pad174[0x180 - 0x174];
    Hit hit;                    /* 0x180: power 20 */
    boss_HitQueue hits;         /* 0x1D0 */
    f32 gravity;                /* 0x5E0: per second^2 */
    f32 radius;                 /* 0x5E4 */
    f32 boundRandom;            /* 0x5E8: read from the table, but not used */
    f32 initialZSpeed;          /* 0x5EC */
    f32 unknown_5F0;
    u8 pad5F4[0x600 - 0x5F4];
    boss_Effect dust;           /* 0x600: fx_bs4_hashira1_m */
    boss_Sound bounce;          /* 0x6E0: bpnk_obj_bound */

    boss_ThrowObjectPink();
};

enum boss_LaserState {
    LASER_READY = 0,
    LASER_BEGIN = 1,            /* never used, the ray begins with LASER_SHOOT */
    LASER_SHOOT = 2,
    LASER_END = 3               /* gets thinner and is gone after half a second */
};

/* The ray of the laser attack. boss_Pink_stateLaser moves its start and its direction. */
struct boss_LaserPink : boss_bossBase {
    simd::Vector start;         /* 0x130 */
    simd::Vector end;           /* 0x140 */
    f32 width;                  /* 0x150 */
    f32 length;                 /* 0x154 */
    f32 growth;                 /* 0x158: length per second */
    boss_Pink *boss;            /* 0x15C */
    Hit hit;                    /* 0x160: power 20 */
    boss_HitQueue hits;         /* 0x1B0 */
    f32 maxLength;              /* 0x5C0 */
    u8 pad5C4[0x5D0 - 0x5C4];
    boss_Effect endEffect;      /* 0x5D0: fx_bs4_laser2_m */
    boss_Effect startEffect;    /* 0x6B0: fx_bs4_laser3_m */
    boss_Effect endEffect2;     /* 0x790: fx_bs4_laser4_m */
    boss_Effect hitEffect;      /* 0x870: fx_bs4_laser6_m, on the player */

    boss_LaserPink();
};

/* sizeof is 0x950. */

/* A demo; strDemo_createEvent finds it by its name. */
struct Demo {
    virtual void unknown_00();
    virtual void unknown_04();
    virtual void start();       /* 0x08 */
    virtual s32 isRunning();    /* 0x0C: only the low byte counts */
};

/* The end of the fight in the story: removes the bosses and the enemies, plays the demo and removes itself when it is over
 * (boss::DemoProxy). */
struct boss_DemoProxy : Entity {
    u8 pad58[0x60 - 0x58];
    boss_CameraHold camera;     /* 0x60 */
    Demo *demo;                 /* 0xC0: s008a_b or s008a_g */

    boss_DemoProxy();
    virtual ~boss_DemoProxy() throw();
    virtual void update();
};

/* sizeof is 0xD0. */

extern "C" {
void boss_Pink_construct(boss_Pink *self);
/* One function for each state; they run in every frame. */
void boss_Pink_stateDance(boss_Pink *self);
void boss_Pink_stateWarp(boss_Pink *self);
void boss_Pink_stateDefeated(boss_Pink *self);
void boss_Pink_stateChase(boss_Pink *self);
void boss_Pink_stateDamage(boss_Pink *self);
void boss_Pink_stateDamage2(boss_Pink *self);
void boss_Pink_stateElectric(boss_Pink *self);
void boss_Pink_stateCaught(boss_Pink *self);
void boss_Pink_stateThrow(boss_Pink *self);
void boss_Pink_stateLaser(boss_Pink *self);
void boss_Pink_stateStart(boss_Pink *self);
void boss_Pink_stateWaitTransform(boss_Pink *self);
void boss_Pink_stateTransform(boss_Pink *self);
void boss_Pink_stateEnding(boss_Pink *self);
void boss_Pink_stateGenieDance(boss_Pink *self);
void boss_Pink_showFace(boss_Pink *self, s32 face);
void boss_Pink_createEffects(boss_Pink *self);
s32 boss_Pink_chooseNextState(boss_Pink *self);
s32 boss_Pink_chooseAttack(boss_Pink *self);
void boss_Pink_shootElectricBalls(boss_Pink *self);
u128 boss_Pink_findSpotAround(boss_Pink *self, f32 distance);
f32 angleOfXY(f32 x, f32 y);
void boss_ManagerPink_construct(boss_ManagerPink *self, void *parent);
void boss_ManagerPink_createLights();
void boss_GimmickManager_construct(boss_GimmickManager *self);
void boss_LightCtrl_construct(boss_LightCtrl *self);
void boss_Pillar_stateRise(boss_Pillar *self);
void boss_Pillar_stateSink(boss_Pillar *self);
void boss_GimmickManager_stateStart(boss_GimmickManager *self);
void boss_GimmickManager_stateBreak(boss_GimmickManager *self);
void boss_GimmickManager_stateSecondHalfEnd(boss_GimmickManager *self);
void boss_GimmickManager_stateGameEnd(boss_GimmickManager *self);
void boss_GimmickManager_stateSinkPillars(boss_GimmickManager *self);
void boss_Curtain_open(boss_Curtain *self);
void boss_BGMCtrl_stop(boss_BGMCtrl *self);
void boss_EnemyManagerPink_createDancers(boss_EnemyManagerPink *self);
void boss_EnemyManagerPink_throwIn(boss_EnemyManagerPink *self, const char *name);
u8 boss_EnemyManagerPink_isDancing(boss_EnemyManagerPink *self, const char *name);
void boss_EnemyManagerPink_stopDance(boss_EnemyManagerPink *self, const char *name);
simd::Octaword boss_EnemyManagerPink_getDance(boss_EnemyManagerPink *self, s32 index);
Entity *boss_EnemyManagerPink_createEnemy(boss_EnemyManagerPink *self, const char *name);
void boss_EnemyDance_construct(boss_EnemyDance *self);
void boss_PillarPoints_construct(boss_PillarPoints *self);
void boss_StagePoints_destruct(boss_StagePoints *self);
void boss_ElectricBall_construct(boss_ElectricBall *self, u128 position, u128 direction, boss_Pink *boss);
void boss_ThrowObjectPink_construct(boss_ThrowObjectPink *self, u128 position, boss_Pink *boss);
simd::Octaword boss_ThrowObjectPink_findName(boss_ThrowObjectPink *self);
void boss_ThrowObjectPink_stateBounce(boss_ThrowObjectPink *self);
void boss_ThrowObjectPink_stateDrop(boss_ThrowObjectPink *self);
void boss_ThrowObjectPink_stateFall(boss_ThrowObjectPink *self);
void boss_ThrowObjectPink_stateRise(boss_ThrowObjectPink *self);
void boss_ThrowObjectPink_pushApart(boss_ThrowObjectPink *self);
void boss_LaserPink_stateShoot(boss_LaserPink *self);
void boss_StageLight_construct(boss_StageLight *self);
void boss_LightCtrl_apply(boss_LightCtrl *self);
void boss_LightCtrl_stateSwitchToDark(boss_LightCtrl *self);
void boss_LightCtrl_stateSwitchToBright(boss_LightCtrl *self);
void boss_LightCtrl_stateFadeToBright(boss_LightCtrl *self);
void boss_LightCtrl_stateFadeToDark(boss_LightCtrl *self);
void boss_LaserPink_construct(boss_LaserPink *self, boss_Pink *boss);
void boss_DemoProxy_construct(boss_DemoProxy *self);
void boss_Drag_construct(boss_Drag *self, Entity *target, s32 mode, f32 seconds);
void boss_playMotion(PuppetModel *model, const simd::Octaword *motion, s32 slot, u8 fromStart, f32 blend);

extern const void *boss_Pink_vtable[], *boss_ManagerPink_vtable[], *boss_GimmickManager_vtable[], *boss_Pillar_vtable[];
extern const void *boss_Curtain_vtable[], *boss_BGMCtrl_vtable[], *boss_LightCtrl_vtable[], *boss_EnemyManagerPink_vtable[];
extern const void *boss_ElectricBall_vtable[], *boss_ThrowObjectPink_vtable[], *boss_LaserPink_vtable[];
extern const void *boss_DemoProxy_vtable[];
extern const void *boss_StagePoints_vtable[], *boss_PillarPoints_vtable[], *boss_EnemyDance_vtable[];

extern boss_Motion boss_Pink_motions[45];
extern boss_Motion boss_Curtain_motions[2];
extern const char *boss_Pink_effectNames[16];
/* The names of the states, for the debug display (Japanese). */
extern const char *boss_Pink_stateNames[18], *boss_Pillar_stateNames[3], *boss_Curtain_stateNames[3];
extern const char *boss_EnemyManagerPink_stateNames[1], *boss_BGMCtrl_stateNames[1], *boss_GimmickManager_stateNames[5];
extern const char *boss_ThrowObjectPink_stateNames[2], *boss_LaserPink_stateNames[1], *boss_LightCtrl_stateNames[1];

extern u128 boss_Pink_throwPlace;   /* in front of the pillars; also where it warps back to */
extern u128 boss_Pink_startPlace;
extern const u128 boss_Pink_namePlayer;             /* "player" */
extern u128 boss_EnemyManagerPink_nameEnemy;  /* "enemy" */
extern const u128 boss_ElectricBall_nameFlame;      /* "flame" */
extern const u128 boss_PillarPoints_prefix;         /* "hashira_" */
extern simd::Vector boss_Pink_laserAim;  /* where the laser points to */
}

#endif
