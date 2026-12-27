#ifndef GAME_BOSSES_SPECTER_H
#define GAME_BOSSES_SPECTER_H

/*
 * Specter, the last boss, in his flying chair: the first fight in the stage specter1_c, the second one in specter2_a.
 *
 *   boss_ManagerSpecter          lives as long as the stage and creates the others
 *     boss_StartDemoSP1          specter1_c, only the first time: the demo; creates boss_Specter at its end
 *     boss_StartDemoSP2          specter2_a: player and friend in two capsules; the player has to break free
 *     boss_LiftField             specter2_a: the floor of nine parts that sink and rise ...
 *       boss_Floar               ... one of them
 *     boss_Specter               the boss
 *       boss_ShildSp             the shield around him while he attacks
 *       boss_MissileLauncher     fires several missiles, one after the other
 *         boss_MissileSpecter    a missile that comes down on the player
 *       boss_LaserSpecter        the beam from his finger (SPECTER_LASER)
 *       boss_ThrowObjectSpecter  the big head that he throws on the arena (SPECTER_THROW)
 *       boss_FakeSpecter         one of the three Specters after he has split; one of them is the real one (SPECTER_DOUBLES)
 *       boss_Explosion           the dome of his own explosion (SPECTER_EXPLOSION)
 */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/manager.h"
#include "game/bosses/specter_parts.h"

/* What boss_Specter_getFight returns: the digit in the name of the stage. */
enum boss_SpecterFight {
    SPECTER_FIRST_FIGHT = 0,        /* specter1_c */
    SPECTER_SECOND_FIGHT = 1        /* specter2_a */
};

/* The states. The comments give the names that the game shows for them, translated. The game has names only for 0 to 14, and from
 * SPECTER_RETURN on each shows the name of the next one: a name for that state is missing in the list. */
enum boss_SpecterState {
    SPECTER_READY = 0,              /* junbichuu, in preparation: does nothing */
    SPECTER_FLY = 1,                /* jouku idou, moving in the sky: flies about and fires missiles */
    SPECTER_LASER = 2,              /* laser */
    SPECTER_THROW = 3,              /* throw: the big head */
    SPECTER_BODY_ATTACK = 4,        /* taiatari: flies into the player */
    SPECTER_SPLIT = 5,              /* bunshin kaishi, the doubles begin */
    SPECTER_DOUBLES = 6,            /* bunshin kougeki 0, attack of the doubles */
    SPECTER_BEATEN = 7,             /* getchu sare, caught: takes all his energy and lets him fall; nothing begins it */
    SPECTER_FALL = 8,               /* rakka: falls out of his chair */
    SPECTER_EXPLOSION = 9,          /* jishin bakuhatsu, explosion of himself: a dome around him */
    SPECTER_DOWN_DAMAGE = 10,       /* down damage: hit again while he lies there */
    SPECTER_RETURN = 11,            /* flies back into his chair */
    SPECTER_GO_HIGH = 12,           /* jouku e, into the sky */
    SPECTER_GO_LOW = 13,            /* teikuu e, down to a low height */
    SPECTER_START = 14,             /* SP2 start: waits at the beginning of the second fight */
    SPECTER_CAUGHT = 15             /* getchu chuu: shrinks and disappears in the net */
};

/* How he looks at the player while he moves (boss_Specter::turnMode). */
enum boss_SpecterTurnMode {
    SPECTER_TURNS_NOT = 0,
    SPECTER_TURNS_NOT_THROW = 1,    /* the same; during SPECTER_THROW */
    SPECTER_TURNS = 2,              /* with SpecterParam::turnSpeed */
    SPECTER_TURNS_AT_ONCE = 3
};

/* The row of b_SpecterParam.exdb. The names are the ones of its columns, with their spelling. Lengths in units, times in seconds. */
struct SpecterParam {
    Octaword name;
    f32 bodyAttackMaxTime;          /* 0x20: length of one body attack */
    f32 bodyAttackMoveTurn;         /* 0x24: how fast he turns to the player while he flies at him */
    f32 bodyAttackSpeed;            /* 0x28: units per second */
    f32 bodyAttackSpeedDown;        /* 0x2C: braking: this share of the speed per second */
    f32 bodyAttackWaitTurn;         /* 0x30: how fast he turns before and after */
    f32 downAccelerator;            /* 0x34: of the missiles, on the way down */
    f32 downGravity;                /* 0x38 */
    f32 downReturnTime;             /* 0x3C: of the flight back into the chair */
    f32 hpMax;                      /* 0x40 */
    f32 laserContinueTime;          /* 0x44: length of the laser */
    f32 laserMissileStartDelay;     /* 0x48: the missiles that come with the laser: until the first ... */
    f32 laserMissileStartInterval;  /* 0x4C: ... and between two */
    f32 laserMoveSpeed;             /* 0x50: of the flight to the place for the laser */
    f32 laserSpeed;                 /* 0x54: how fast the beam grows, units per second */
    f32 laserTargetSeekSpeed;       /* 0x58: how fast the laser follows the player */
    f32 lowHight;                   /* 0x5C */
    f32 missileInterval;            /* 0x60: between two missiles while he flies */
    f32 missileModeTime;            /* 0x64: read, not used */
    f32 moveSpeed;                  /* 0x68: read, not used */
    f32 riseAccelerator;            /* 0x6C: of the missiles, on the way up */
    f32 riseFirstSpeed;             /* 0x70 */
    f32 riseGravity;                /* 0x74 */
    f32 specialAttackTime;          /* 0x78: between two throws of the big head */
    f32 specterScalse;              /* 0x7C: size of the boss */
    f32 startHight;                 /* 0x80: height at which he flies */
    f32 toHigherTime;               /* 0x84: read, not used */
    f32 toLowerTime;                /* 0x88: of the way down */
    f32 turnSpeed;                  /* 0x8C: radians per second */
    s32 bodyAttackCount;            /* 0x90: body attacks in a row */
    s32 laserMissileCount;          /* 0x94 */
    s32 moveContinue;               /* 0x98: flights in the state SPECTER_FLY */
    s32 throwObjectAttackCount;     /* 0x9C: how often the head falls */
};

/* The beam from his finger. It grows until it meets a wall. */
struct boss_LaserSpecter : boss_bossBase {
    u128 start;             /* 0x130: the finger; boss_Specter_stateLaser writes it */
    u128 end;               /* 0x140 */
    f32 width;              /* 0x150: 1, and thinner at the end */
    f32 length;             /* 0x154: units */
    f32 speed;              /* 0x158: units per second */
    Entity *boss;           /* 0x15C: it does not hit him */
    boss_HitValues hit;     /* 0x160: power 20 */
    f32 speedSetting;       /* 0x1B0: SpecterParam::laserSpeed */
    boss_Effect tip;        /* 0x1C0: fx_sp2_laser2_m */
    boss_Effect muzzle;     /* 0x2A0: fx_sp2_laser3_m */
    boss_Effect impact;     /* 0x380: fx_sp2_laser4_m, along the wall */
    boss_Effect struck;     /* 0x460: fx_sp2_laser6_m, on the player */

    boss_LaserSpecter(struct boss_Specter *boss);
    virtual ~boss_LaserSpecter() throw();
    virtual void onKill();
    virtual void interact();
    virtual void doUpdate();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0x540. */

enum boss_LaserSpecterState {
    LASER_SHINES = 1,
    LASER_ENDS = 2          /* becomes thinner in half a second and disappears */
};

/* The shield around the boss while he attacks: only something to look at. */
struct boss_ShildSp : boss_bossBase {
    boss_Effect glow;       /* 0x130: fx_sp2_shield2_m */
    boss_FloatSlide alpha;  /* 0x210: how much it shows, 0 to 1 */

    boss_ShildSp();
    virtual ~boss_ShildSp() throw() {}
    virtual void onKill();
    virtual WorldMatrix getWorldMatrix();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

enum boss_ShildSpState {
    SHIELD_SHOWS = 1,
    SHIELD_ENDS = 2         /* fades out in 0.2 seconds and is removed */
};

/* Fires missiles from above the boss: the last one comes down where the player is, the others 40 units around him. */
struct boss_MissileLauncher : boss_bossBase {
    s32 count;              /* 0x124: missiles left */
    f32 interval;           /* 0x128: seconds between two */
    f32 time;               /* 0x12C: seconds until the next one */
    struct boss_Specter *boss; /* 0x130 */

    /* matching device: the last argument is 0; as an argument it is made before the name. */
    boss_MissileLauncher(u128 position, s32 count, f32 delay, f32 interval, struct boss_Specter *boss, u128 nowhere);
    virtual ~boss_MissileLauncher() throw() {}
    virtual void onKill();
    virtual void doUpdate();
};

/* A missile: up into the sky first, then down to its target. */
struct boss_MissileSpecter : boss_bossBase {
    u128 unknown_130;       /* 0x130: speed at the beginning, about Y; not used */
    u128 unknown_140;       /* 0x140: acceleration about Y; not used */
    s64 serial;             /* 0x150: number of its hit; not used */
    SceneryModel *innerMark; /* 0x158: fx_sp2_shoujun1_m on the floor, turns to the left */
    SceneryModel *outerMark; /* 0x15C: fx_sp2_shoujun2_m, becomes smaller in the first two seconds of the way down */
    f32 markSize;           /* 0x160: 4 to 2 */
    f32 markAngle;          /* 0x164: radians */
    f32 unknown_168;        /* 0x168: 1 */
    boss_Curve curve;       /* 0x170: first the way up, then the way down */
    u128 target;            /* 0x220: on the floor */
    f32 unknown_230;
    f32 speed;              /* 0x234: a tenth of it is the way in one frame, in units (probably) */
    f32 acceleration;       /* 0x238: per second */
    s32 unknown_23C;
    struct boss_Specter *boss; /* 0x240 */
    f32 riseGravity;        /* 0x244: this and the next ones from SpecterParam */
    f32 riseFirstSpeed;     /* 0x248 */
    f32 riseAccelerator;    /* 0x24C */
    f32 downGravity;        /* 0x250 */
    f32 downAccelerator;    /* 0x254 */
    boss_Effect jet;        /* 0x260: fx_sp2_missile2_m */
    boss_Sound shotSound;   /* 0x340: spe_missile_shot, never started */
    boss_Sound flySound;    /* 0x3C0: spe_missile_fly */
    boss_Sound hitSound;    /* 0x440: spe_a_missile_hit */

    boss_MissileSpecter(u128 position, u128 target, struct boss_Specter *boss);
    virtual ~boss_MissileSpecter() throw();
    virtual void onKill();
    virtual void interact();
    virtual WorldMatrix getWorldMatrix();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0x4C0. */

enum boss_MissileSpecterState {
    MISSILE_RISES = 2,
    MISSILE_FALLS = 3
};

/* The big head (of the boss Goliac) that he throws: it comes up behind him, falls on the middle several times and goes away again. */
struct boss_ThrowObjectSpecter : boss_bossBase {
    bool isDone;            /* 0x124: it goes away; the boss begins his next state */
    s32 count;              /* 0x128: SpecterParam::throwObjectAttackCount */
    boss_Effect landing;    /* 0x130: fx_sp2_gorinage1_m, never started */
    boss_Sound flySound;    /* 0x210: spe_head_flying */
    boss_Sound landSound;   /* 0x290: spe_head_landing */
    boss_VectorSlide place; /* 0x310 */

    boss_ThrowObjectSpecter();
    virtual ~boss_ThrowObjectSpecter() throw() {}
    virtual void onKill();
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0x360. */

enum boss_ThrowObjectSpecterState {
    HEAD_FALLS = 1          /* all of its way, from coming up to going away */
};

/* One of the three Specters after he has split. A hit on the real one hurts him and ends the attack. Called FakeSpecter0 to 2. */
struct boss_FakeSpecter : boss_bossBase {
    boss_Puppet *chair;     /* 0x124 */
    s32 volleys;            /* 0x128: how often he still shoots */
    s32 number;             /* 0x12C: 0 to 2 */
    bool isReal;            /* 0x130 */
    boss_Effect chairEffect; /* 0x140: fx_sp2_chair1_m; the others have fx_sp2_chair2_m */
    boss_Effect unknown_220; /* 0x220: has no name */
    boss_Effect muzzle;     /* 0x300: fx_sp2_beam2_m at the right hand */
    boss_Effect vanishing;  /* 0x3E0: fx_sp2_warp2_m */
    boss_Sound unknown_4C0; /* 0x4C0: has no name */
    boss_Sound voiceHit;    /* 0x540: spe_vo_miyabutta (you saw through it): the real one is hit */
    boss_Sound voiceMissed; /* 0x5C0: spe_vo_hazure (wrong) */
    boss_Sound voiceLaugh;  /* 0x640: spe_vo_hahaha, at the beginning */
    boss_Sound shotSound;   /* 0x6C0: COM3_Rifle_Shoot */

    boss_FakeSpecter(s32 number, bool isReal);
    virtual ~boss_FakeSpecter() throw();
    virtual void onKill();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0x740. */

enum boss_FakeSpecterState {
    FAKE_WAITS = 0,
    FAKE_ATTACKS = 1,
    FAKE_VANISHES = 2,
    FAKE_IS_DONE = 3        /* has shot often enough */
};

/* The dome that grows around the boss: hits the player and pushes him away. */
struct boss_Explosion : boss_bossBase {
    f32 unknown_124;        /* 0x124: 6, not used */
    boss_Motion growth;     /* 0x130: fx_sp2_dome_scale_m, its size and brightness; the end of it is the end of the dome */
    boss_Effect flash;      /* 0x160: fx_sp2_dome2_m */
    s64 serial;             /* 0x240: number of its hit */

    boss_Explosion();
    virtual ~boss_Explosion() throw() {}
    virtual void onKill();
    virtual void interact();
    virtual void doUpdate();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0x250. */

/* One of the nine parts of the floor in specter2_a: numbers 0 to 7 are the outer ones, 8 is the one in the middle. */
struct boss_Floar : boss_bossBase {
    boss_Sound moveSound;   /* 0x130: COM2_MoveFloor_Stop_Wood_XL */
    boss_Sound unknown_1B0; /* 0x1B0: COM2_PC_Damage_Electric, never started */
    boss_VectorSlide place; /* 0x230 */

    boss_Floar(s32 number);
    virtual ~boss_Floar() throw() {}
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0x280. */

enum boss_FloarState {
    FLOAR_RESTS = 1,
    FLOAR_SINKS = 2,        /* shakes, goes up by boss_Floar_rise, down by 30, waits and comes back */
    FLOAR_RETURNS = 3       /* comes back at once */
};

/* The floor of specter2_a: lets its parts sink in patterns. */
struct boss_LiftField : boss_bossBase {
    boss_Floar *floors[9];  /* 0x124 */
    f32 share;              /* 0x148: 0.4, never changed; decides between two patterns */
    boss_VectorSlide unknown_150[9]; /* constructed, not used */

    boss_LiftField();
    virtual ~boss_LiftField() throw() {}
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0x420. */

enum boss_LiftFieldState {
    LIFT_READY = 0,
    LIFT_FIRST_HALF = 1,    /* 0, 1, 2, 3 sink */
    LIFT_SECOND_HALF = 2,   /* 4, 5, 6, 7 */
    LIFT_CROSS_1 = 3,       /* 0, 1, 4, 5 */
    LIFT_CROSS_2 = 4,       /* 2, 3, 6, 7 */
    LIFT_ONE_BY_ONE = 5,    /* one in each second, 0 to 7 */
    LIFT_ALMOST_ALL = 6,    /* 1, 2, 3, 5, 6, 7; 0 and 4 stay */
    LIFT_WAIT = 7,          /* until all are back, then the next pattern */
    LIFT_ALL_UP = 8,        /* before an attack that needs the whole floor */
    LIFT_RESTART = 9        /* after it: all up, then a pattern at random */
};

/* The demo of specter1_c: he comes on a turtle with four engines. Another run of the stage leaves it out (demoSkip). */
struct boss_StartDemoSP1 : boss_bossBase {
    boss_Puppet *body;      /* 0x124; model is the turtle */
    boss_Puppet *chair;     /* 0x128 */
    boss_Util_MotionCamera *camera; /* 0x12C */
    boss_DemoEvent event;   /* 0x130 */
    boss_Motion face;       /* 0x190: dem_sp1c_faceanm_m: which of the faces he shows */
    boss_Stream speech;     /* 0x1C0: D_S014 */
    boss_Effect chairEffect; /* 0x1D0: fx_sp2_chair1_m */
    boss_Effect engines[4]; /* 0x2B0: fx_sp1_Tburner1_m at the legs of the turtle */
    boss_Sound turtleSound1; /* 0x630: gol_a_turtle_d014_1 to 4, after 0, 1, 4 and 7 seconds */
    boss_Sound turtleSound2, turtleSound3, turtleSound4;

    boss_StartDemoSP1();
    virtual ~boss_StartDemoSP1() throw();
    virtual void onKill();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0x830. */

enum boss_StartDemoSP1State {
    DEMO_WAITS = 0,         /* until the speech can play */
    DEMO_PLAYS = 1
};

/* Something that floats up and down. */
struct boss_Sway {
    u128 offset;

    boss_Sway() {}
};

/* The beginning of specter2_a: player and friend (Sayaka if the player is Satoru, otherwise Satoru) hang in two capsules. The object itself
 * is the capsule of the player (origin, scenery): electric shocks go through it until the player has broken it from inside. Then the
 * friend flies to the side in the other capsule, and Specter begins to fight. After a lost fight all this is left out (demoEnd). */
struct boss_StartDemoSP2 : boss_bossBase {
    SceneryModel *capsule;  /* 0x124: a_sp2_a_capsule around the friend, during the fight, too */
    boss_Puppet *friendModel; /* 0x128 */
    u128 friendDirection;   /* 0x130 */
    u128 friendGoal;        /* 0x140: where the friend is in the fight */
    boss_Sway sway[2];      /* 0x150: of the capsule of the player and of the friend */
    f32 swayTime[2];        /* 0x170: seconds, from a number at random on */
    SceneryModel *unknown_178; /* 0x178: a_sp2_a_uso, probably a picture behind the arena */
    f32 capsuleEnergy;      /* 0x17C: of the capsule of the player: 21; hits take it away */
    boss_Effect shocks[2];  /* 0x180: fx_sp2_capsule_shock */
    boss_Effect broken;     /* 0x340: fx_sp2_capsule_broke */
    boss_Sound shockSound;  /* 0x420: COM2_PC_Damage_Electric */
    boss_Sound metalSound;  /* 0x4A0: COM2_Explosion_Metal */
    boss_Sound iceSound;    /* 0x520: COM2_Explosion_Ice */
    boss_Sound hitSound1;   /* 0x5A0: COM2_Saru_Get5 */
    boss_Sound hitSound2;   /* 0x620: COM2_Saru_Get2 */
    boss_Sound burstSound;  /* 0x6A0: Mech_PunchGar_Bakuretu_Hit */
    boss_Sound freeSound;   /* 0x720: COM2_StageClear_Effect */
    boss_VectorSlide friendPlace; /* 0x7A0 */
    boss_ColorFlash flash;  /* 0x7F0: of the capsule of the player */
    boss_HitHistory lastHits; /* 0x830 */

    boss_StartDemoSP2();
    virtual ~boss_StartDemoSP2() throw() {}
    virtual void onKill();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual WorldMatrix getWorldMatrix();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

/* sizeof is 0xAC0. */

enum boss_StartDemoSP2State {
    CAPSULE_CLOSED = 1,     /* shocks, and hits count */
    CAPSULE_BREAKS = 2,     /* one second */
    CAPSULE_FREE = 3        /* the player is free; the friend flies to the side */
};

struct boss_Specter : boss_bossBase, boss_MonkeyPart, boss_HitListener, boss_PlayerListener {
    boss_Puppet *chair;     /* 0x130; model is his body */
    boss_DemoEvent event;   /* 0x140: stops the game during the cuts to another camera */
    u128 chairPlace;        /* 0x1A0 */
    bool sitsInChair;       /* 0x1B0: false after he fell out: then only his body can be hit, and the chair stays above */
    f32 bodySpeed;          /* 0x1B4: units per second, in SPECTER_BODY_ATTACK */
    u128 fallSpeed;         /* 0x1C0: units per second, in SPECTER_FALL */
    boss_LaserSpecter *laser; /* 0x1D0 */
    s32 unknown_1D4;
    bool isHigh;            /* 0x1D8: flies at startHight; false at lowHight */
    u128 laserTarget;       /* 0x1E0: follows the player */
    f32 specialTime;        /* 0x1F0: seconds since the last throw; after specialAttackTime he throws again */
    boss_DizzyStars stars;  /* 0x200 */
    s32 turnMode;           /* 0x2F0: boss_SpecterTurnMode */
    f32 fullEnergy;         /* 0x2F4: this and the next ones from b_SpecterParam.exdb (SpecterParam) */
    f32 turnSpeed;          /* 0x2F8 */
    f32 bodySize;           /* 0x2FC: specterScalse */
    f32 startHight;         /* 0x300 */
    f32 lowHight;           /* 0x304 */
    f32 moveSpeed;          /* 0x308 */
    f32 laserMoveSpeed;     /* 0x30C */
    f32 laserMissileStartDelay; /* 0x310 */
    f32 laserMissileStartInterval; /* 0x314 */
    f32 laserTargetSeekSpeed; /* 0x318 */
    f32 laserContinueTime;  /* 0x31C */
    f32 missileInterval;    /* 0x320 */
    f32 missileModeTime;    /* 0x324 */
    f32 bodyAttackSpeed;    /* 0x328 */
    f32 bodyAttackWaitTurn; /* 0x32C */
    f32 bodyAttackMaxTime;  /* 0x330 */
    f32 bodyAttackSpeedDown; /* 0x334 */
    f32 bodyAttackMoveTurn; /* 0x338 */
    f32 downReturnTime;     /* 0x33C */
    f32 toHigherTime;       /* 0x340 */
    f32 toLowerTime;        /* 0x344 */
    f32 specialAttackTime;  /* 0x348 */
    s32 moveContinue;       /* 0x34C */
    s32 laserMissileCount;  /* 0x350 */
    s32 bodyAttackCount;    /* 0x354 */
    boss_Effect chairEffect; /* 0x360: fx_sp2_chair1_m */
    boss_Effect warp;       /* 0x440: fx_sp2_warp1_m, where he was before he split */
    boss_Effect appearing[3]; /* 0x520: fx_sp2_warp2_m, where the doubles appear */
    boss_Effect flying[3];  /* 0x7C0: fx_sp2_warp3_m, on the way there */
    boss_Effect laserCharge; /* 0xA60: fx_sp2_laser5_m at his finger */
    boss_Effect ko;         /* 0xB40: fx_sp2_ko_m */
    boss_Sound voiceKoreha; /* 0xC20: spe_vo_koreha; the voices are named by their first word */
    boss_Sound voiceUorya;  /* 0xCA0: before the laser he does not say it: never started */
    boss_Sound voiceKiete;  /* 0xD20: before his explosion */
    boss_Sound voiceHora;   /* 0xDA0: at each body attack: "there!" */
    boss_Sound voiceSorya;  /* 0xE20 */
    boss_Sound voiceKorede; /* 0xEA0: before he splits */
    boss_Sound voiceHahaha; /* 0xF20: after the body attacks */
    boss_Sound voiceMiyabutta; /* 0xFA0 */
    boss_Sound voiceHazure; /* 0x1020 */
    boss_Sound voiceItta;   /* 0x10A0: "ouch": down damage */
    boss_Sound voiceUwa;    /* 0x1120: falls */
    boss_Sound voiceKuso;   /* 0x11A0: falls */
    boss_Sound voiceBokuno; /* 0x1220: beaten */
    boss_Sound voiceKanpai; /* 0x12A0: beaten, "you win" */
    boss_Sound voiceAkke;   /* 0x1320: the player is beaten */
    boss_Sound voiceAhaha;  /* 0x13A0 */
    boss_Sound voiceYousha; /* 0x1420: before the throw */
    boss_Sound flySound;    /* 0x14A0: spe_flying_LP */
    boss_Sound laserSound;  /* 0x1520: spe_laser_LP */
    boss_Sound headFlySound; /* 0x15A0: spe_head_flying */
    boss_Sound headLandSound; /* 0x1620: spe_head_landing */
    boss_Sound missileShotSound; /* 0x16A0: spe_missile_shot */
    boss_Sound missileFlySound; /* 0x1720: spe_missile_fly */
    boss_Sound missileHitSound; /* 0x17A0: spe_a_missile_hit */
    boss_Sound explosionSound; /* 0x1820: spe_wide_attak */
    boss_Sound bodyAttackSound; /* 0x18A0: spe_dush_attack */
    boss_Sound splitSound;  /* 0x1920: spe_triple_start */
    boss_Sound appearSound; /* 0x19A0: spe_triple_app */
    boss_Sound tripleSound; /* 0x1A20: spe_triple_attack */
    boss_Sound laserChargeSound; /* 0x1AA0: ZAKO_buta_charge */
    boss_Sound laserSuckSound; /* 0x1B20: COM3_Tamecyu */
    boss_Sound fallSound;   /* 0x1BA0: COM2_Fall_B */
    boss_Sound landingSound; /* 0x1C20: COM2_Landing_M */
    boss_Sound unknown_1CA0; /* 0x1CA0: started before his explosion, but it has no name */
    boss_Sound koSound;     /* 0x1D20: ZAKO_mh_Explosion2 */
    boss_Sound fireStartSound; /* 0x1DA0: ZAKO_light_fire_start */
    boss_Sound fireStopSound; /* 0x1E20: ZAKO_light_fire_stop */
    boss_Sound dashSound;   /* 0x1EA0: st_saru_dars_force, gets its name twice */
    boss_Sound starsSound;  /* 0x1F20: COM2_Saru_PiyoPiyo */
    boss_Push push;         /* 0x1FA0 */
    boss_Energy energy;     /* 0x2020 */
    boss_VectorSlide move;  /* 0x2040: the place of the boss on the ways that have a goal */
    boss_VectorSlide chairMove; /* 0x2090: the place of the chair while he is not in it */
    boss_ColorFlash flash;  /* 0x20E0 */
    boss_FloatSlide unknown_2120; /* 1, and 0 after he has split for the first time; nothing reads it */
    boss_VectorSlide doubles[3]; /* 0x2140: the ways of the three lights to where the doubles appear */
    boss_HitHistory lastHits; /* 0x2230 */
    void *resistances;      /* 0x24C0: how each kind of hit works on him, table "specter02" */
    boss_HitList hits;      /* 0x24D0 */
    boss_ShapeList shapes;  /* 0x28E0 */
    boss_HitReaction reaction; /* 0x2D70 */
    boss_PlayerEnergy playerEnergy; /* 0x2D90 */
    boss_Util_MotionCamera *camera; /* 0x2D94: of the laser and of the split */
    u8 unknown_2D98[0x2DB0 - 0x2D98];
    u128 center;            /* 0x2DB0: the doubles go around this place */
    f32 angle;              /* 0x2DC0: a fifth of it are radians */
    u128 radius;            /* 0x2DD0: half of their distance, (0, 0, 30) */

    boss_Specter();
    virtual ~boss_Specter() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onKill();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void interact();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);

    virtual void onDamage(f32 power);
    virtual void onFlinch();
    virtual void onKnockDown();
    virtual void onPlayerHurt();
    virtual void onPlayerBeaten();
    virtual void *getProfile();
    virtual s32 getMonkeyValue04();
    virtual f32 getMonkeyValue08();
    virtual f32 getMonkeyValue0C();
    virtual void onMonkey14();
    virtual s32 getMonkeyValue18();
    virtual void onMonkey1C();
    virtual void onCaught();
    virtual void followNet(u128 key, const WorldMatrix *net);
};

/* sizeof is 0x2DE0. */

inline boss_Energy::boss_Energy(boss_Specter *owner, f32 zero)
{
    owner->energy.energy = zero;
    owner->energy.full = zero;
    owner->energy.before = zero;
    owner->energy.isKept = false;
    owner->energy.name = 0;
}

inline boss_ColorFlashBase::boss_ColorFlashBase(boss_Specter *owner)
{
    owner->flash.color = 0;
    owner->flash.colors = 0;
    owner->flash.loops = 1;
    owner->flash.strength = 1.0f;
    owner->flash.rate = 1.0f;
    owner->flash.index = 0;
    owner->flash.tick = 0;
    owner->flash.skeleton = 0;
}

inline boss_ColorFlashBase::boss_ColorFlashBase(boss_StartDemoSP2 *owner)
{
    owner->flash.color = 0;
    owner->flash.colors = 0;
    owner->flash.loops = 1;
    owner->flash.strength = 1.0f;
    owner->flash.rate = 1.0f;
    owner->flash.index = 0;
    owner->flash.tick = 0;
    owner->flash.skeleton = 0;
}

inline boss_FloatSlide::boss_FloatSlide(boss_Specter *owner, f32 zero)
{
    owner->unknown_2120.value = zero;
    owner->unknown_2120.time = zero;
    owner->unknown_2120.target = zero;
    owner->unknown_2120.speed = zero;
}

inline boss_Stream::boss_Stream(boss_StartDemoSP1 *owner)
{
    owner->speech.number = -1;
    owner->speech.time = 0.0f;
}

extern "C" s64 D_006A2F28;              /* counts the blows: Hit::serial */
static inline s64 nextSerial() { return D_006A2F28++; }

inline boss_HitValues::boss_HitValues(boss_LaserSpecter *owner)
{
    owner->hit.direction = 0;
    owner->hit.position = 0;
    owner->hit.power = 0.0f;
    owner->hit.kind = 0;
    owner->hit.serial = nextSerial();
}

inline boss_FloatSlide::boss_FloatSlide(boss_ShildSp *owner)
{
    owner->alpha.value = 0.0f;
    owner->alpha.time = 0.0f;
    owner->alpha.target = 0.0f;
    owner->alpha.speed = 0.0f;
}

struct boss_ManagerSpecter : boss_Manager {
    boss_Specter *boss;     /* 0x5C: 0 while the demo of the first fight runs */

    boss_ManagerSpecter(const Octaword &name);
    virtual ~boss_ManagerSpecter() throw() {}
    virtual void onDebugSquare();
    virtual void onDebugTriangle(); /* he splits */
};

extern "C" {
/* The digit of the stage: boss_SpecterFight. */
s32 boss_Specter_getFight(void);
boss_ManagerSpecter *boss_ManagerSpecter_create(const Octaword &name);
}

#endif
