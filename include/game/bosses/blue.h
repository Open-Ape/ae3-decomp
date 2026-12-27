#ifndef GAME_BOSSES_BLUE_H
#define GAME_BOSSES_BLUE_H

/*
 * The blue boss. The fight changes between two objects:
 *
 *   boss_Blue   "Blue", on his motorcycle. He drives through the streets of the stage, shoots with a shotgun and throws
 *               dynamite. When his energy falls below the next threshold (duel0, duel1, duel2 of the table) he gets off.
 *   boss_Blue2  "Blue2", on foot at the end of the stage with a gatling gun. After duelTime seconds he gets on again.
 *
 * Each creates the other one and removes itself; the energy lives on under the name "blueHP". docs/game/bosses.md tells
 * the whole fight. Offsets in the comments are those of the American and the European version.
 */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/boss_base.h"
#include "game/entity/boss_Manager.h"
#include "game/entity/boss_Util_MotionCamera.h"

/* The destructors are written in blue.cpp, the tables of virtual functions lie elsewhere. */
#pragma interface

/* ---- What a boss is made of. Other bosses use these parts as well. ---- */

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

/* Gets a message when the player loses energy (boss_PlayerEnergy_watch compares it with playerEnergy of the last frame). */
struct boss_PlayerListener {
    virtual void onPlayerHurt();            /* 0x00 */
    virtual void onPlayerDead();            /* 0x04 */
};

/* Gets the messages of boss_DamageMeter, one frame after the hit. */
struct boss_DamageListener {
    virtual void onHit();                   /* 0x00: at each hit, after onDamage */
    virtual void onDamage(f32 power);       /* 0x04: at each hit */
    virtual void onReaction08();            /* 0x08: always together with onSmallDamage */
    virtual void onSmallDamage();           /* 0x0C: power 5 to 14 */
    virtual void onReaction10();            /* 0x10: at each hit while the boss reacts, also a weak one, and with onBigDamage */
    virtual void onBigDamage();             /* 0x14: power 14 and more, or hits of 10 together, see sum */
    virtual void onKnockBack();             /* 0x18: power 5 and more */
};

/* Decides how a boss reacts to a hit. boss_HitReaction_hit enters a hit, boss_HitReaction_report sends the messages. */
struct boss_DamageMeter {
    const void *vtable;
    bool messages[7];       /* 0x04: the ones to be sent */
    bool reacts;            /* 0x0B: hits of power 5 and more stop what the boss does (boss_HitReaction_setFlinches) */
    bool addsUp;            /* 0x0C: hits in a short time are added up (boss_HitReaction_setAddsUp) */
    f32 sum;                /* 0x10: hits within 0.5 s after the one before; the first does not count */
    f32 power;              /* 0x14: of the last hit */
    f32 unknown_18;
    f32 sumTime;            /* 0x1C: seconds until sum begins at 0 again */
};

/* What effects, sounds and the shaking of the camera have in common: they start at once or after a delay, and end when their
 * owner begins another state (boss_Attachment_countDown). */
struct boss_Trigger {
    const void *vtable;
    char mark[0x20];        /* 0x04: the point of the model where it is */
    s32 unknown_24;
    f32 delay;              /* 0x28: seconds until it starts */
    boss_bossBase *owner;   /* 0x2C */
    s32 place;              /* 0x30: what it moves with (boss_Attachment_getMatrix) */
    s32 ownerState;         /* 0x34 */
    bool unknown_38;
    bool staysAlive;        /* 0x39: boss_Attachment_setStopsWithIt */
    bool runsWithoutOwner;  /* 0x3A */
};

/* An effect from the effect files (boss_Effect_init gives it its name). */
struct boss_Effect : boss_Trigger {
    simd::Octaword name;    /* 0x40 */
    simd::Vector position;  /* 0x60 */
    simd::Vector unknown_70;
    simd::Vector size;      /* 0x80 */
    u8 pad90[0xE0 - 0x90];
};

/* A sound or a sentence of the voice (boss_Sound_init gives it its name). */
struct boss_Sound : boss_Trigger {
    simd::Octaword name;    /* 0x40 */
    u8 pad60[0x7A - 0x60];
    bool unknown_7A;
    bool unknown_7B;
    bool unknown_7C;
};

/* The camera trembles for a while. */
struct boss_CameraShake : boss_Trigger {
    f32 unknown_3C, unknown_40, unknown_44, unknown_48;     /* handed to cameras_shake */
};

/* A number that goes to a target in a given time. */
struct boss_Fade {
    const void *vtable;
    f32 value;
    f32 time;               /* 0x08: seconds left */
    f32 target;             /* 0x0C */
    f32 rate;               /* 0x10: change per second */
};

/* A vector that goes to a target in a given time. */
struct boss_VectorFade {
    const void *vtable;
    simd::Vector value;     /* 0x10 */
    f32 time;               /* 0x20: seconds left */
    simd::Vector target;    /* 0x30 */
    simd::Vector rate;      /* 0x40 */
};

/* The push after a hit. */
struct boss_KnockBack {
    const void *vtable;
    f32 time;               /* 0x04: seconds */
    simd::Vector direction; /* 0x10 */
    simd::Vector velocity;  /* 0x20: what is added in this frame */
    WorldMatrix matrix;     /* 0x30 */
    f32 strength;           /* 0x70 */
};

/* The energy with its gauge. It is stored under a name, so that the next object of the same boss goes on with it. */
struct boss_Energy {
    const void *vtable;
    f32 value;              /* 0x04 */
    f32 before;             /* 0x08: value of the last frame; one frame never takes more than one hit from it */
    f32 maximum;            /* 0x0C */
    const char *name;       /* 0x10 */
    bool active;            /* 0x14 */
};

/* Colors the model for a moment after a hit (boss_ColorFlash_start). */
struct boss_ColorFlash {
    const void *vtable;
    simd::Vector color;     /* 0x10 */
    const void *keys;       /* 0x20: the colors and times that it runs through */
    s32 loops;              /* 0x24 */
    f32 strength;           /* 0x28 */
    f32 speed;              /* 0x2C */
    s32 index, frame;       /* 0x30 */
    void *model;            /* 0x38 */
};

/* The last eight hits, so that one blow counts once. */
struct boss_HitHistory {
    Hit entry[8];
    s32 next;               /* 0x280: where the next one goes */
};

/* The lamp on the head of the monkey: blue, below 66 percent of the energy yellow, below 33 percent red (boss_Lamp_setEnergy). */
struct boss_Lamp {
    s32 color;              /* 0x00: 0 blue, 1 yellow, 2 red */
    s32 unknown_04;
    void *model;            /* 0x08 */
    bool off;               /* 0x0C */
    boss_Effect light[3];   /* 0x10: red, yellow, blue */
};

/* The camera of a demo that belongs to a boss; boss_CameraBase is its base class (boss_DemoEvent_construct constructs it). */
struct boss_DemoCamera {
    const void *vtable;
    WorldMatrix place;      /* 0x10 */
    bool hasPlace;          /* 0x50 */
    bool unknown_51;
    bool running;           /* 0x52 */
};

/* A long sound that is read from the disc while it plays. */
struct boss_Stream {
    s32 handle;             /* -1: none */
    f32 time;               /* 0x04: seconds */
};

/* A model with a skeleton that plays motions by their short names (boss_Puppet_construct constructs it). 0x1F0 bytes. */
struct boss_Puppet {
    u8 pad00[0x80];
    u128 scale;             /* 0x80 */
    u8 pad90[0xAC - 0x90];
    bool visible;           /* 0xAC */
    bool unknown_AD;
    f32 unknown_B0, unknown_B4;
    u8 padB8[0x114 - 0xB8];
    f32 blendTime;          /* 0x114: seconds between two motions */
    u8 pad118[0x121 - 0x118];
    bool blends;            /* 0x121 (probably) */
    u8 pad122[0x180 - 0x122];
    WorldMatrix matrix;     /* 0x180 */
    u8 pad1C0[0x1D0 - 0x1C0];
    f32 weight;             /* 0x1D0: 0 to 1, between the two motions of boss_Puppet_playPair */
    u8 pad1D4[0x1F0 - 0x1D4];
};

/* One line of the motion tables. */
struct boss_MotionEntry {
    const char *name;       /* the short name: "MOVE" */
    const char *motion;     /* "bos_blu_drive1_a_m" */
    const char *next;       /* the one that follows, or 0 */
    bool loops;
};

/* A curve between two points, for a way around a corner. */
struct boss_Curve {
    WorldMatrix basis[2];
    simd::Vector point;     /* 0x80: at t, if flags has bit 0 */
    simd::Vector tangent;   /* 0x90 */
    void *coefficients;     /* 0xA0 */
    f32 t;                  /* 0xA4: 0 to 1 */
    s32 flags;              /* 0xA8 */
    s32 closed;             /* 0xAC */

    boss_Curve(u128 start, u128 middle, u128 end);
};

/* A throw under gravity; boss_Throw_solve finds what is missing. */
struct boss_Throw {
    f32 start;              /* height where it begins */
    f32 end;                /* height where it lands */
    f32 time;               /* seconds */
    f32 peak;               /* greatest height */
    f32 gravity;
    f32 speed;              /* upwards, at the beginning */
};

/* ---- The table of the fight ---- */

/*
 * One row of b_BlueParam.exdb: row 1 if one of three switches of the game is on (boss_isRematch, probably the harder modes), else
 * row 0. The names are the ones of the columns. The number behind each is what the game takes if the column is missing
 * (Exdbb_BlueParam_readRow); the real numbers are on the disc.
 */
struct boss_BlueParam {
    simd::Octaword name;
    f32 angleLimit;             /* 0x20, 0.8: radians; enemies come from a generator within this angle of the view */
    f32 angleLimit2;            /* 0x24, 2.0: radians; enemies outside of this angle go away */
    f32 blueHPMax;              /* 0x28, 100: energy */
    f32 damageBlinking;         /* 0x2C, 2.0: seconds he blinks after big damage */
    f32 din_gravity;            /* 0x30, 400: the four din_ and exp_ columns are not read by this file, */
    f32 din_radius;             /* 0x34, 2.5: boss_Dinamite_construct has the same numbers as constants */
    f32 din_time;               /* 0x38, 5.0 */
    f32 duel0;                  /* 0x3C, 0.8: at this part of the energy he gets off the first time */
    f32 duel1;                  /* 0x40, 0.5 */
    f32 duel2;                  /* 0x44, 0.2 */
    f32 duelInterval0;          /* 0x48, 4.0: seconds of rest between two bursts of the gatling gun, in the first duel */
    f32 duelInterval1;          /* 0x4C, 3.0 */
    f32 duelInterval2;          /* 0x50, 2.5 */
    f32 duelTime;               /* 0x54, 30: seconds on foot */
    f32 exp_radius;             /* 0x58, 30 */
    f32 exp_wait;               /* 0x5C, 0.5 */
    f32 genintervalTime;        /* 0x60, 1.0: seconds between two attempts to create an enemy */
    f32 hitStopTimeL;           /* 0x64, 0.15: the three are copied into boss_Blue, but not used there */
    f32 hitStopTimeM;           /* 0x68, 0.125 */
    f32 hitStopTimeS;           /* 0x6C, 0.1 */
    f32 interval;               /* 0x70, 2.0: seconds until the same generator works again */
    f32 moveCounter;            /* 0x74, 180: speed of the counterattack, units of length per second */
    f32 moveSpeed;              /* 0x78, 80: normal speed */
    f32 moveTurbo;              /* 0x7C, 120: speed of the dash */
    f32 nearLimit;              /* 0x80, 20: enemies come from generators farther away from the camera */
    f32 nockBackRate;           /* 0x84, 4.0: strength of the push after a hit */
    f32 nockBackTime;           /* 0x88, 0.5: seconds */
    f32 noramalAttackDistMax;   /* 0x8C, 400: he attacks if the player is nearer */
    f32 noramalAttackDistMin;   /* 0x90, 50: and not as near as this */
    f32 outerTime;              /* 0x94, 0.5: seconds outside of the view after which an enemy goes away */
    f32 shotGunDiffusion;       /* 0x98, 0.1: how far the bullets spread: units to the side per unit of the way */
    f32 specialAttackInterval;  /* 0x9C, 25: copied into boss_Blue, but not used there */
    f32 staminaMax;             /* 0xA0, 500 */
    f32 staminaTurbo;           /* 0xA4, 80: stamina that he loses per second */
    f32 turboOnDistance;        /* 0xA8, 50: he dashes if the player is nearer */
    f32 turnAngleLimitCamera;   /* 0xAC, 0.3: compared with cosines, see boss_Blue_shouldTurn */
    f32 turnAngleLimitPlayer;   /* 0xB0, 2.5: as a cosine always true, so probably once an angle */
    f32 turnMinimumDistance;    /* 0xB4, 120: he turns round only farther away than this */
    s32 EnemyMax;               /* 0xB8, 5: enemies at the same time */
    s32 shotGunBullet;          /* 0xBC, 9: bullets of one shot */
};

/* ---- The streets ---- */

/*
 * The stage is a grid of 5 by 5 cells. A cell with two even numbers is one of the 9 crossings, one with two odd numbers one of the
 * 4 blocks, and the other 12 are the streets between two crossings. The numbers grow where the coordinates fall.
 */

struct boss_BlueCell {
    union {
        struct {
            s32 x, z;
        };
#ifndef VERSION_SCPS_15096
        s64 both;           /* the later versions compare both numbers at once */
#endif
    };
};

/* A street with its direction (24 of them), and where he can go at the next crossing. */
struct boss_BlueCrossing {
    s32 fromX, fromZ;       /* the crossing that he leaves */
    s32 x, z;               /* the street */
    s32 weight[4];          /* chances of the ways +z, -z, +x, -x at the next crossing: 25, 50, or 0 for closed or back */
};

/* ---- Blue on the motorcycle ---- */

enum boss_BlueState {               /* the names are the game's, boss_Blue_stateNames */
    BLUE_PREPARING = 0,             /* does nothing */
    BLUE_DEMO = 1,                  /* he gets off, becomes boss_Blue2 */
    BLUE_WAIT = 2,                  /* tired after a dash or an escape: stands for 3 seconds */
    BLUE_MOVE = 3,                  /* drives and chooses attacks: the normal state */
    BLUE_DASH = 4,                  /* drives fast until the stamina is used up */
    BLUE_TURN = 5,
    BLUE_THREAT = 6,                /* after big damage, before the counterattack; hits do not count */
    BLUE_COUNTER = 7,               /* fast, chases the player for 10 seconds, attacks more */
    BLUE_ESCAPE = 8,                /* drives to a crossing far from the player */
    BLUE_RESET = 9,                 /* has no function */
    BLUE_SHOTGUN = 10,
    BLUE_DYNAMITE = 11,
    BLUE_SHORT_SHOTGUN = 12,
    BLUE_SHORT_DYNAMITE = 13,       /* has no function */
    BLUE_SMALL_DAMAGE = 14,
    BLUE_BIG_DAMAGE = 15,
    BLUE_DEFEATED = 16,
    BLUE_BEFORE_DEMO = 17,          /* falls from the motorcycle, the energy is below the threshold */
    BLUE_CAUGHT = 18,
    BLUE_NEXT_DEMO = 19             /* has no function */
};

/* What boss_Blue::fade holds: the sizes of two effects. */
enum boss_BlueFade { DRIVE_SMOKE = 0, DASH_SMOKE = 1 };

/* Where the player is, seen from Blue. */
enum boss_BlueSide { BLUE_LEFT = 0, BLUE_FRONT = 1, BLUE_RIGHT = 2, BLUE_BEHIND = 3 };

/* Blue on his motorcycle (the object "Blue"). Created by boss_ManagerBlue_create and by boss_Blue2_stateReturn. */
#ifdef VERSION_SCPS_15096
struct boss_Blue : boss_bossBase, boss_MonkeyPart, boss_PlayerListener, boss_DamageListener {
#else
struct boss_Blue : boss_MonkeyPart, boss_PlayerListener, boss_DamageListener, boss_bossBase {   /* the last one at 0x10 */
#endif
    /* origin of boss_bossBase is roadPosition + sway + slide + push */
    simd::Vector roadPosition;      /* 0x140: on the curve */
    simd::Vector sway;              /* 0x150: he does not drive straight */
    simd::Vector slide;             /* 0x160: from braking in a turn, fades away */
    simd::Vector push;              /* 0x170: from hits, fades away */
    f32 swayAngle;                  /* 0x180: radians */
#ifndef VERSION_SCPS_15096
    simd::Vector lastPosition;      /* 0x190: roadPosition of the last step */
    simd::Vector olderPosition;     /* 0x1A0: and of the one before */
#endif
    boss_BlueCell previousCell;     /* 0x1B0 */
    boss_BlueCell cell;             /* 0x1B8 */
    simd::Vector wayOut;            /* 0x1C0: direction in which he leaves the present cell */
    simd::Vector nextWay;           /* 0x1D0: direction in which he will leave the next crossing */
    simd::Vector wayIn;             /* 0x1E0: direction in which he came into the present cell */
    u8 pad1F0[0x10];
    simd::Vector netOffset;         /* 0x200: from the net while he is caught */
    boss_Puppet *gun;               /* 0x210; the body is boss_bossBase::model */
    boss_Puppet *bike;              /* 0x214 */
    simd::Octaword dynamite;        /* 0x220: name of the one in his hand */
    boss_DemoCamera demoCamera;     /* 0x240 */
    f32 ramPause;                   /* 0x2A0: seconds; after that running into the player counts as a new hit */
    u32 ramSerial;                  /* 0x2A4: number of the present hit */
    boss_Util_MotionCamera *motionCamera; /* 0x2A8 */
    boss_Lamp lamp;                 /* 0x2B0 */
    boss_Stream *stream;            /* 0x560: boss_Blue2 gets it after the demo */
    bool inDemo;                    /* 0x564: he stands at 0, larger than usual */
    boss_Effect exhaustLeft;        /* 0x570 */
    boss_Effect exhaustRight;       /* 0x650 */
    boss_Effect driveSmoke;         /* 0x730 */
    boss_Effect dashSmoke;          /* 0x810 */
    boss_Effect muzzleFlash;        /* 0x8F0 */
    boss_Effect shell1;             /* 0x9D0: never started here */
    boss_Effect fallDust;           /* 0xAB0 */
    boss_Effect defeatEffect;       /* 0xB90 */
    boss_Effect shell;              /* 0xC70: the empty shell that falls from the gun */
    boss_Effect threatEffect;       /* 0xD50 */
    boss_Effect counterStart;       /* 0xE30 */
    boss_Effect unnamedEffect;      /* 0xF10: started, but never gets a name */
    boss_CameraShake ramShake;      /* 0xFF0 */
    boss_Sound voiceGunman;         /* 0x1040: the names are those of the sounds: blu_vo_gunman */
    boss_Sound voiceSaigo;          /* 0x10C0 */
    boss_Sound voiceKizuwo;         /* 0x1140 */
    boss_Sound voiceZyukka;         /* 0x11C0 */
    boss_Sound voiceSora;           /* 0x1240 */
    boss_Sound voiceMoratta;        /* 0x12C0 */
    boss_Sound voiceKurae;          /* 0x1340 */
    boss_Sound voiceUgokuna;        /* 0x13C0 */
    boss_Sound voiceHissatsu;       /* 0x1440 */
    boss_Sound voiceKu;             /* 0x14C0 */
    boss_Sound voiceGuwa;           /* 0x1540 */
    boss_Sound voiceShimatta;       /* 0x15C0 */
    boss_Sound voiceYaruna;         /* 0x1640 */
    boss_Sound voiceGecchu;         /* 0x16C0 */
    boss_Sound driveSound;          /* 0x1740 */
    boss_Sound dashSound;           /* 0x17C0 */
    boss_Sound gunshotSound;        /* 0x1840 */
    boss_Sound reloadSound;         /* 0x18C0 */
    boss_Sound throwSound;          /* 0x1940 */
    boss_Sound fallSound;           /* 0x19C0 */
    boss_Sound rockSound;           /* 0x1A40 */
    boss_Sound counterSound;        /* 0x1AC0 */
    boss_Sound brakeSound;          /* 0x1B40 */
    boss_Fade fade[3];              /* 0x1BC0: index boss_BlueFade; the last one is not used */
    boss_KnockBack knockBack;       /* 0x1C00 */
    boss_Energy energy;             /* 0x1C80 */
    boss_ColorFlash flash;          /* 0x1CA0 */
    boss_DamageMeter damage;        /* 0x1CE0 */
    boss_VectorFade fall;           /* 0x1D00: he falls 15 units forward from the motorcycle */

    /* copies of the table, see boss_BlueParam */
    f32 blueHPMax;                  /* 0x1D50 */
    f32 staminaMax;                 /* 0x1D54 */
    f32 staminaTurbo;               /* 0x1D58 */
    f32 moveSpeed;                  /* 0x1D5C */
    f32 moveTurbo;                  /* 0x1D60 */
    f32 moveCounter;                /* 0x1D64 */
    f32 turboOnDistance;            /* 0x1D68 */
    s32 shotGunBullet;              /* 0x1D6C */
    f32 shotGunDiffusion;           /* 0x1D70 */
    f32 nockBackRate;               /* 0x1D74 */
    f32 nockBackTime;               /* 0x1D78 */
    f32 turnAngleLimitPlayer;       /* 0x1D7C */
    f32 turnAngleLimitCamera;       /* 0x1D80 */
    f32 turnMinimumDistance;        /* 0x1D84 */
    f32 normalAttackDistMin;        /* 0x1D88 */
    f32 normalAttackDistMax;        /* 0x1D8C */
    f32 hitStopTimeS;               /* 0x1D90 */
    f32 hitStopTimeM;               /* 0x1D94 */
    f32 hitStopTimeL;               /* 0x1D98 */
    f32 unknown_1D9C[6];            /* 0x1D9C: all 1.0 */
    f32 damageBlinking;             /* 0x1DB4 */
    f32 duelThreshold;              /* 0x1DB8: duel0, duel1 or duel2, the next one below his energy; -1 after the last */
    f32 duel[3];                    /* 0x1DBC */
    u8 pad1DC8[0x1DD8 - 0x1DC8];
    f32 specialAttackInterval;      /* 0x1DD8: read, but not used */

    boss_HitHistory hits;           /* 0x1DE0 */
    void *hitTable;                 /* 0x2070: the row "boss2", what each kind of hit does (DamageReceiver_getReaction) */
    f32 playerEnergy;               /* 0x2074: of the last frame */
    f32 unknown_2078, unknown_207C;
    f32 stamina;                    /* 0x2080 */
    boss_Curve way;                 /* 0x2090: through the present cell */
    f32 speed;                      /* 0x2140: units of length per second */
    f32 targetSpeed;                /* 0x2144: speed goes to it in about a second */
    f32 unknown_2148;               /* 0x2148: 0, or 1 while he brakes after a dash */
    bool chasesPlayer;              /* 0x214C: at crossings he takes the way to the player */
    bool goesToTarget;              /* 0x214D: or the way to targetCell */
    boss_BlueCell targetCell;       /* 0x2150 */
    bool moves;                     /* 0x2158: boss_Blue_drive ran in this frame */
    s32 unknown_215C;
    s32 stateAfterAttack;           /* 0x2160 */
    s32 attacks;                    /* 0x2164: 1 or 2 shots, or dynamites, in a row */
    f32 unknown_2168;
    u8 pad216C[0x217C - 0x216C];
    f32 speedBeforeTurn;            /* 0x217C */
    s32 stateAfterTurn;             /* 0x2180 */
    f32 counterTime;                /* 0x2184: seconds since the counterattack began */
    f32 counterTimeMax;             /* 0x2188 */
    u8 pad218C[4];
    u8 counterTimeRuns;             /* 0x2190 */

    boss_Blue();
};                                  /* 0x21A0; in the Japanese version 0x2170 */

/* ---- Blue on foot ---- */

enum boss_Blue2State {              /* the names are the game's, boss_Blue2_stateNames */
    BLUE2_PREPARING = 0,            /* does nothing */
    BLUE2_DEMO = 1,                 /* the second half of the demo in which he takes the gatling gun */
    BLUE2_SHOOT = 2,                /* 5 seconds (the first time 2), a bullet each tenth of a second */
    BLUE2_REST = 3,                 /* duelInterval0, 1 or 2 seconds */
    BLUE2_DOWN = 4,                 /* defeated, can be caught */
    BLUE2_CAUGHT = 5,
    BLUE2_RETURN = 6                /* gets on the motorcycle again: creates boss_Blue */
};

/* Blue on foot with the gatling gun (the object "Blue2"). Created by boss_Blue_stateDemo. */
struct boss_Blue2 : boss_bossBase, boss_MonkeyPart, boss_PlayerListener, boss_DamageListener {
    simd::Vector aim;               /* 0x130: goes to the player, 4 times the distance and 20 units per second */
    boss_Puppet *gatling;           /* 0x140; the body is boss_bossBase::model */
    f32 aimWeight;                  /* 0x144: 0 to 1, between the motions to the left and to the right */
    f32 duelTime;                   /* 0x148: seconds since the demo */
    boss_Util_MotionCamera *motionCamera; /* 0x14C */
    boss_DemoCamera demoCamera;     /* 0x150 */
    boss_Lamp lamp;                 /* 0x1B0 */
    boss_Stream *stream;            /* 0x460: from boss_Blue; 0 if the demo was skipped */
    f32 duelInterval[3];            /* 0x464: copies of the table, see boss_BlueParam */
    f32 duelTimeMax;                /* 0x470 */
    f32 blueHPMax;                  /* 0x474 */
    boss_Effect muzzleFlash;        /* 0x480 */
    boss_Effect defeatEffect;       /* 0x560 */
    boss_Sound voiceKiken;          /* 0x640: the names are those of the sounds: blu_vo_kiken */
    boss_Sound voiceSaigo;          /* 0x6C0 */
    boss_Sound voiceKizuwo;         /* 0x740 */
    boss_Sound voiceZyukka;         /* 0x7C0 */
    boss_Sound voiceKurae;          /* 0x840 */
    boss_Sound voiceZikanda;        /* 0x8C0 */
    boss_Sound voiceGecchu;         /* 0x940 */
    boss_Sound gatlingSound;        /* 0x9C0 */
    boss_Sound gatlingEndSound;     /* 0xA40 */
    boss_ColorFlash flash;          /* 0xAC0 */
    boss_Energy energy;             /* 0xB00 */
    boss_HitHistory hits;           /* 0xB20 */
    f32 playerEnergy;               /* 0xDB0: of the last frame */
    boss_DamageMeter damage;        /* 0xDB4 */

    virtual void *query(u128 part);
    virtual void onPlayerHurt();
    virtual void onPlayerDead();
    virtual void onDamage(f32 power);
    virtual void *getProfile();
    virtual s32 getMonkeyValue04();
    virtual f32 getMonkeyValue08();
    virtual f32 getMonkeyValue0C();
    virtual void onMonkey14();
    virtual s32 getMonkeyValue18();
    virtual void onMonkey1C();
    virtual void onCaught();
    virtual void followNet(u128 key, const WorldMatrix *net);
    boss_Blue2();
    virtual ~boss_Blue2() throw();
};                                  /* 0xDE0 */

/* ---- Dynamite ---- */

enum boss_DinamiteState {           /* the names are the game's, boss_Dinamite_stateNames */
    DINAMITE_PREPARING = 0,
    DINAMITE_HELD = 1,              /* in his hand; boss_Blue_throwDynamite throws it */
    DINAMITE_THROWN = 2,
    DINAMITE_LANDED = 3             /* lies still and explodes after fuseTime */
};

/* The dynamite that Blue throws, named Dinamite00000, Dinamite00001, ... It explodes also when somebody hits it. */
struct boss_Dinamite : boss_bossBase {
    simd::Vector target;            /* 0x130: where it shall land */
    simd::Vector start;             /* 0x140 */
    u8 pad150[4];
    f32 heldTime;                   /* 0x154: seconds; Blue sets it to 0 as long as he holds it */
    f32 peak;                       /* 0x158: greatest height of the throw */
    WorldMatrix rotation;           /* 0x160 */
    WorldMatrix spin;               /* 0x1A0: rotation of one frame, random */
    bool splits;                    /* 0x1E0: becomes five new ones after a second in the air */
    simd::Vector fusePosition;      /* 0x1F0 */
    f32 gravity;                    /* 0x200 */
    f32 throwTime;                  /* 0x204 */
    f32 radius;                     /* 0x208 */
    f32 explosionRadius;            /* 0x20C: not used here (the meaning comes from exp_radius of the table) */
    f32 fuseTime;                   /* 0x210: seconds from the landing to the explosion */
    s16 fuseEffect[2];              /* 0x214: handle of the burning fuse, -1 for none */
    boss_CameraShake explosionShake; /* 0x218 */
    boss_Sound sound;               /* 0x270 */
    boss_HitHistory hits;           /* 0x2F0 */
    boss_Throw flight;              /* 0x580 */
    simd::Vector velocity;          /* 0x5A0: units of length per second */
    u8 pad5B0[0x10];

    boss_Dinamite() throw();
};                                  /* 0x5C0 */

/* ---- The two managers ---- */

/* Creates the boss and the manager of the enemies when the stage begins. */
struct boss_ManagerBlue : boss_Manager {
    void *boss;                     /* 0x5C: boss_Blue; not updated when Blue gets off */

    boss_ManagerBlue();
    virtual ~boss_ManagerBlue() throw();
};

struct EntityHandle {
    Entity *entity;
    s32 unknown_04;

    EntityHandle() : entity(0) {}
};

/* Gets each enemy from the generator that created it. */
struct boss_EnemyListener {
    virtual void onEnemyCreated(s32 generator, Entity *enemy);
};

/* Lets eight generators of the stage create enemies where the player looks, and removes the ones he left behind. */
struct boss_EnemyManagerBlue : boss_bossBase, boss_EnemyListener {
    EntityHandle generator[8];      /* 0x128: enemy_generator0 to 7 */
    f32 generatorDelay[8];          /* 0x168: seconds until it may work again */
    EntityHandle enemy[16];         /* 0x188 */
    f32 unseenTime[16];             /* 0x208: seconds that the enemy was outside of the view, all together */
    f32 time;                       /* 0x248: seconds since the last attempt */
    s32 enemyMax;                   /* 0x24C: copies of the table, see boss_BlueParam */
    f32 angleLimit;                 /* 0x250 */
    f32 angleLimit2;                /* 0x254 */
    f32 genintervalTime;            /* 0x258 */
    f32 outerTime;                  /* 0x25C */
    f32 interval;                   /* 0x260 */
    f32 nearLimit;                  /* 0x264 */

    virtual const char *getStateName();
    virtual void onEnemyCreated(s32 generator, Entity *enemy);
    boss_EnemyManagerBlue();
    virtual ~boss_EnemyManagerBlue() throw();
};                                  /* 0x270 */

extern "C" {
void boss_Blue_construct(boss_Blue *self);
void boss_Blue_attachEffects(boss_Blue *self);
void boss_Blue_readParameters(boss_Blue *self);
void boss_Blue2_create(boss_Stream *stream);
void boss_Blue2_construct(boss_Blue2 *self, boss_Stream *stream);
void boss_Dinamite_construct(boss_Dinamite *self);
void boss_EnemyManagerBlue_construct(boss_EnemyManagerBlue *self);
void boss_EnemyManagerBlue_findGenerators(boss_EnemyManagerBlue *self);

void boss_VectorFade_construct(boss_VectorFade *self);
void boss_KnockBack_construct(boss_KnockBack *self);
void boss_HitHistory_construct(boss_HitHistory *self);
s32 boss_HitHistory_isNew(boss_HitHistory *self, const Hit *hit);
}

#endif
