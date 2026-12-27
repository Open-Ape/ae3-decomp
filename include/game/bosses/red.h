#ifndef GAME_BOSSES_RED_H
#define GAME_BOSSES_RED_H

/*
 * The red monkey (boss::Red), the boss of the stages boss5_a, boss5_b and boss5_c. He fights with a staff that burns at
 * both ends and with farts.
 *
 *   boss_ManagerRed          lives as long as the stage and creates the boss
 *     boss_Red               the boss
 *       boss_RedEffects      all his effects and sounds
 *       boss_EnemyManagerRed throws small enemies into the fight, only in boss5_a
 *       boss_HadouDan        the ball of gas that he shoots at the player (state RED_FART_WAVE)
 *       boss_FireWave        the wave of flames on the ground (RED_FIRE_WAVE, RED_FART_EXPLOSION_2)
 *       boss_Fart            the cloud (RED_FART)
 */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/manager.h"
#include "game/bosses/red_parts.h"

/* What boss_Red_getStage returns: the last letter of boss5_a. */
enum boss_RedStage {
    RED_STAGE_A = 0,
    RED_STAGE_B = 1,        /* with two traps on switches */
    RED_STAGE_C = 2,        /* the last fight, on a narrow bridge along Z; ends with the clear demo */
    RED_STAGE_D = 3         /* after the fight: he only waits to be caught (no manager is created for it) */
};

/* The states, with the names that the game shows for them. */
enum boss_RedState {
    RED_READY = 0,          /* junbichuu: does nothing */
    RED_DEMO = 1,           /* demo: the end of the fights in boss5_a and boss5_b, he escapes */
    RED_CLEAR_DEMO = 2,     /* clear demo: the end of the fight in boss5_c */
    RED_WAIT = 3,           /* taiki */
    RED_MOVE = 4,           /* idou: walks sideways around the player */
    RED_COMBO = 5,          /* boujutsu combo: six blows with the staff and a last one */
    RED_SOMERSAULT = 6,     /* somersault */
    RED_SHORT_ATTACK = 7,   /* kinsetsu kougeki: one blow at close range */
    RED_DASH_ATTACK = 8,    /* tosshin kougeki: dashes forward with the staff */
    RED_FART_WAVE = 9,      /* onara hadou: shoots a boss_HadouDan */
    RED_FIRE_WAVE = 10,     /* kaenha: sends a boss_FireWave over the ground */
    RED_JUMP = 11,          /* jump: away from the player */
    RED_FART = 12,          /* onara: leaves a boss_Fart */
    RED_FART_EXPLOSION = 13, /* onara bakuhatsu: lights the fart, player is near */
    RED_FART_EXPLOSION_2 = 14, /* onara bakuhatsu 2: lights the fart, player is far away */
    RED_GUARD = 15,         /* guard */
    RED_COUNTER = 16,       /* kougeki counter (attack counter): his guard is broken, or a hit stops him */
    RED_DAMAGE = 17,        /* damage: never used */
    RED_DOWN = 18,          /* down: a strong hit throws him over; also the end of the energy */
    RED_WAIT_FOR_CATCH = 19, /* gettyu machi: beaten, waits for the net */
    RED_CAUGHT = 20         /* gettyu chuu: shrinks and disappears in the net */
};

/* A row of b_RedParam.exdb: row 0 for the first fight, row 1 for a rematch. The names are the ones of the columns, with
 * their spelling (Exdbb_RedParam_readRow reads them). Lengths in units, times in seconds. */
struct RedParam {
    Octaword name;
    f32 jumpMoveMinDistance; /* 0x20: not used */
    f32 jumpMoveSpeed;      /* 0x24: units per second */
    f32 attackMoveDistance; /* 0x28: forward with each blow of the combo */
    f32 attackMoveDistance2; /* 0x2C: length of the dash */
    f32 damageBlinking;     /* 0x30: time without damage after he was down */
    f32 emRespownTime;      /* 0x34: time until the next small enemy */
    f32 guardTimeLimit;     /* 0x38: time in the guard */
    f32 gurdHitstop;        /* 0x3C: not used */
    f32 gurdPointLimit;     /* 0x40: power of the hits that break the guard */
    f32 hadouTrace;         /* 0x44: how much a boss_HadouDan turns to the player in each frame, 0 to 1 */
    f32 hpMax;              /* 0x48 */
    f32 jumpHeatRadius;     /* 0x4C: around the landing place where it holds the player */
    f32 moveCancelDistance; /* 0x50: walking ends when the player is nearer */
    f32 moveTimeLimit;      /* 0x54 */
    f32 onaraWait;          /* 0x58: after the fart, until he turns round again */
    s32 emZakoMax;          /* 0x5C: at most so many small enemies; read, but the fight always takes 1 */
    s32 releasePoint;       /* 0x60: how long the landing, the fart and the wave hold the player (PlayerPart::hold) */
    u8 pad64[0x70 - 0x64];
};

/* All effects and sounds of the red boss. */
struct boss_RedEffects {
    boss_Effect explosion;      /* 0x0000: fx_bs5_exp1 */
    boss_Effect takeOff;        /* 0x00E0: fx_bs5_jump1 */
    boss_Effect landing;        /* 0x01C0: fx_bs5_jump2 */
    boss_Effect sparks;         /* 0x02A0: fx_bs5_sparks1 */
    boss_Effect smoke;          /* 0x0380: fx_bs5_smoke1, never started */
    boss_Effect guard;          /* 0x0460: fx_bs5_gard1 */
    boss_Effect fireLeft;       /* 0x0540: fx_bs5_fire1 at the left end of the staff */
    boss_Effect fireRight;      /* 0x0620 */
    boss_Effect dust;           /* 0x0700: fx_bs5_down1 */
    boss_Effect strongBlow;     /* 0x07E0: fx_bs5_yarare1 on the player */
    boss_Effect blow;           /* 0x08C0: fx_bs5_yarare2 on the player */
    boss_Effect waveCharge;     /* 0x09A0: fx_bs5_hadou1 */
    boss_Effect flame;          /* 0x0A80: fx_bs5_kaen1 */
    boss_Effect demoFart;       /* 0x0B60: fx_dem_bs5a_onara1 or fx_dem_bs5b_onara1 */
    boss_Effect demoSmokeStart; /* 0x0C40: fx_dem_bs5c_smoke1 */
    boss_Effect demoSmoke[3];   /* 0x0D20: fx_dem_bs5c_smoke2 */
    boss_Effect demoSmokeEnd;   /* 0x0FC0: fx_dem_bs5c_smoke3 */
    boss_Effect trap[2];        /* 0x10A0: fx_bs5_shikake1 on the two switches of boss5_b */
    boss_CameraShake shake;     /* 0x1260 */
    boss_Sound swing1, swing2, swing3; /* 0x12B0: BOS8900 to 8902 */
    boss_Sound fart;            /* 0x1430: BOS8903 */
    boss_Sound shout1, shout2, shout3; /* 0x14B0: BOS8904 to 8906 */
    boss_Sound comboEnd;        /* 0x1630: BOS8907 */
    boss_Sound dizzy;           /* 0x16B0: BOS8908 */
    boss_Sound charge;          /* 0x1730: BOS8909 */
    boss_Sound wave;            /* 0x17B0: BOS8910 */
    boss_Sound pain1, pain2, pain3, pain4, pain5; /* 0x1830: BOS8911 to 8915 */
    boss_Sound sound8916;       /* 0x1AB0 */
    boss_Sound guardHit;        /* 0x1B30: BOS8917 */
    boss_Sound guardBroken;     /* 0x1BB0: BOS8918 */
    boss_Sound wait1, wait2;    /* 0x1C30: BOS8919 and 8920 */
    boss_Sound laugh1, laugh2, laugh3; /* 0x1D30: BOS8921 to 8923; the second one also with the wave of flames */
    boss_Sound greetingFirst;   /* 0x1EB0: BOS8924 at the first fight */
    boss_Sound greetingAgain;   /* 0x1F30: BOS8925 at a rematch */
    boss_Sound sound8926;       /* 0x1FB0 */
    boss_Sound beaten1, beaten2; /* 0x2030: BOS8927 and 8928 */
    boss_Sound sound8929;       /* 0x2130 */
    boss_Sound playerBeaten;    /* 0x21B0: BOS8930 */
    boss_Sound greetingB;       /* 0x2230: BOS8934 in boss5_b */
    boss_Sound sound8935;       /* 0x22B0 */
    boss_Sound waveShot;        /* 0x2330: BOS9000 */
    boss_Sound jump;            /* 0x23B0: BOS9001 */
    boss_Sound blowStart;       /* 0x2430: BOS9002 */
    boss_Sound dash;            /* 0x24B0: BOS9003 */
    boss_Sound comboLast;       /* 0x2530: BOS9004 */
    boss_Sound dizzySwing;      /* 0x25B0: BOS9005 */
    boss_Sound fire;            /* 0x2630: BOS9006 */
    boss_Sound explosionSound;  /* 0x26B0: BOS9007 */
    boss_Sound comboVoice;      /* 0x2730: red_vo_kokoga */
    boss_Sound clearDemo;       /* 0x27B0: red_Ddemo */
    boss_Sound fall;            /* 0x2830: COM2_Landing_M */
    boss_Sound stars;           /* 0x28B0: COM2_Saru_PiyoPiyo */

    boss_RedEffects(struct boss_Red *owner);
    ~boss_RedEffects();
};

/* Throws small enemies into the fight in boss5_a: one group of at most one enemy zak_gnd_chi. */
struct boss_EnemyManagerRed : boss_bossBase {
    f32 time;               /* 0x124: seconds since the last one */
    f32 interval;           /* 0x128: seconds, RedParam::emRespownTime */
    s32 count;              /* 0x12C: RedParam::emZakoMax, not used */

    boss_EnemyManagerRed();
    virtual ~boss_EnemyManagerRed() throw() {}
    virtual void doUpdate();
    virtual const char *getStateName(s32 state);
};

/* The ball of gas that the red boss shoots at the player. It turns to the player until it has passed. The boss follows it:
 * when it hits he goes on with RED_FIRE_WAVE. */
struct boss_HadouDan : boss_bossBase {
    f32 speed;              /* 0x124: units per frame */
    bool hitPlayer;         /* 0x128 */
    bool missed;            /* 0x129: gone after 10 seconds, or 200 units away from the middle */
    bool turns;             /* 0x12A */
    f32 radius;             /* 0x12C: units */
    s32 releasePoint;       /* 0x130: RedParam::releasePoint */
    f32 turn;               /* 0x134: RedParam::hadouTrace */
    boss_Effect ball;       /* 0x140: fx_bs5_hadou2 */
    boss_Effect burst;      /* 0x220: fx_bs5_hadou3, where it hits the player */

    boss_HadouDan(u128 position, u128 direction);
    virtual ~boss_HadouDan() throw() {}
    virtual void onKill();
    virtual void interact();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

/* A wave of flames over the ground: a line up to 40 units long. It hits the player once, but also everything else except
 * the boss. */
struct boss_FireWave : boss_bossBase {
    u128 start;             /* 0x130: where it began */
    f32 speed;              /* 0x140: units per second */
    f32 length;             /* 0x144: units */
    s32 frames;             /* 0x148 */
    s32 flameInterval;      /* 0x14C: frames between two flames */
    s64 serial;             /* 0x150: of its hit */
    bool ended;             /* 0x158: hit the player; removed in the next frame */
    boss_Effect flames;     /* 0x160: fx_bs5_kaen2 */
    boss_Effect flame;      /* 0x240: fx_bs5_kaen1, never started */
    boss_Effect burst;      /* 0x320: fx_bs5_exp2, on the player */

    boss_FireWave(u128 position, u128 direction);
    virtual ~boss_FireWave() throw() {}
    virtual void onKill();
    virtual void interact();
    virtual void doUpdate();
    virtual const char *getStateName(s32 state);
};

/* The cloud that he leaves on the side of the player. In one second it moves forward and grows; then it stays without
 * effect until 10 seconds are over. A player inside is held (PlayerPart::hold in red.cpp). */
struct boss_Fart : boss_bossBase {
    Entity *boss;           /* 0x124: it does not hit him */
    bool hitPlayer;         /* 0x128 */
    bool works;             /* 0x129: during the first 1.1 seconds */
    f32 size;               /* 0x12C: 1 is a radius of 13 units */
    f32 unknown_130;
    f32 unknown_134, unknown_138;
    s32 releasePoint;       /* 0x13C: RedParam::releasePoint */
    boss_Effect cloud;      /* 0x140: fx_bs5_onara1 */
    boss_VectorSlide place; /* 0x220 */
    boss_FloatSlide radius; /* 0x270: units */
    boss_HitList hits;      /* 0x290: constructed, not used */

    boss_Fart(u128 position, u128 direction, Entity *boss, f32 size);
    virtual ~boss_Fart() throw() {}
    virtual void onKill();
    virtual void interact();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);
};

/* The blows of one combo or dash. */
struct boss_RedBlows {
    bool hit;               /* 0x00: one of them has hit the player; the effect comes only once */
    s32 number;             /* 0x04: which motion comes next, 0 to 5 */
    s32 count;              /* 0x08: blows so far */
    s64 serial;             /* 0x10: Hit::serial, the same for all of them */
    char motion[32];        /* 0x18: "Combo2" to "Combo7" */

    boss_RedBlows(struct boss_Red *owner);  /* matching device: as boss_FloatSlide */
};

struct boss_Red : boss_bossBase, boss_MonkeyPart, boss_HitListener, boss_PlayerListener {
    boss_DemoEvent event;   /* 0x130: stops the game during the demos */
    s32 leftLight;          /* 0x190: numbers of the two point lights at the ends of the staff */
    s32 rightLight;         /* 0x194 */
    s32 counters;           /* 0x198: how often RED_COUNTER began again before he goes down */
    boss_EnemyManagerRed *enemies; /* 0x19C: only in boss5_a */
    bool unknown_1A0;       /* 0x1A0: true during RED_COUNTER and in a jump; nobody reads it */
    bool unknown_1A1;       /* 0x1A1: true at the end of an attack, while he is open for hits (probably); nobody reads it */
    bool unknown_1A2;
    bool lands;             /* 0x1A3: from the first touch of the ground in a jump until he arrives: interact holds the
                             * player who is near */
    bool unknown_1A4;
    bool staysOnBridge;     /* 0x1A5: doUpdate keeps him and the player inside boss5_c; off in the clear demo */
    bool demoRuns;          /* 0x1A6: the demo has begun; decides how his place gets into the list of monkeys */
    boss_Stream speech;     /* 0x1A8: of the demo */
    boss_Lamp lamp;         /* 0x1B0 */
    boss_DizzyStars stars;  /* 0x460 */
    f32 fullEnergy;         /* 0x550: this and the next ones from b_RedParam (RedParam) */
    f32 guardStrength;      /* 0x554 */
    f32 guardTime;          /* 0x558 */
    f32 guardHitStop;       /* 0x55C: RedParam::gurdHitstop, not used */
    f32 unknown_560;        /* 0x560: 0.1 */
    f32 moveTime;           /* 0x564 */
    f32 moveEndDistance;    /* 0x568 */
    f32 fartTime;           /* 0x56C */
    f32 jumpSpeed;          /* 0x570 */
    f32 jumpMinDistance;    /* 0x574: RedParam::jumpMoveMinDistance, not used */
    f32 comboStep;          /* 0x578 */
    f32 dashLength;         /* 0x57C */
    f32 landingRadius;      /* 0x580 */
    f32 timeSinceCombo;     /* 0x584: seconds; after b_GenelalFloatTbl row 0 he begins the next combo */
    s32 releasePoint;       /* 0x588 */
    bool unknown_58C;
    bool unknown_58D;       /* 0x58D: set by the combo and the dash; nobody reads it */
    PuppetModel *demoModel; /* 0x590: what he climbs in the first demo, the wall in the last one */
    u128 unknown_5A0;       /* 0x5A0: set to 0 by the demos */
    boss_Util_MotionCamera *camera; /* 0x5B0: of the demo */
    f32 downBlinkTime;      /* 0x5B4 */
    boss_Motion demoMotion; /* 0x5C0: eff_cube of the clear demo */
    boss_RedEffects *effects; /* 0x5F0 */
    boss_Push push;         /* 0x600 */
    boss_Energy energy;     /* 0x680 */
    boss_VectorSlide jump;  /* 0x6A0: the place of the boss while he jumps */
    boss_VectorSlide unknown_6F0;
    boss_VectorSlide dash;  /* 0x740: the place of the boss while he dashes */
    boss_VectorSlide demoModelPlace; /* 0x790 */
    boss_FloatSlide fireLight; /* 0x7E0: brightness of the two lights at the staff, 4 while it burns */
    boss_ColorFlash flash;  /* 0x800 */
    boss_HitHistory lastHits; /* 0x840 */
    void *resistances;      /* 0xAD0: how each kind of hit works on him, table "boss4" */
    boss_HitList hits;      /* 0xAE0 */
    boss_ShapeList shapes;  /* 0xEF0 */
    boss_HitReaction reaction; /* 0x1380 */
    boss_PlayerEnergy playerEnergy; /* 0x13A0 */
    bool guardsAll;         /* 0x13A4: the next hit makes him guard */
    bool guardsShots;       /* 0x13A5: the next hit of the slingshot does */
    bool guards;            /* 0x13A6: hits only wear down his guard */
    bool guardBroke;        /* 0x13A7 */
    f32 guardDamage;        /* 0x13A8: power of the hits since the guard began */
    f32 guardSeconds;       /* 0x13AC */
    s32 guardHits;          /* 0x13B0 */
    u128 jumpGoal;          /* 0x13C0 */
    u128 jumpDirection;     /* 0x13D0 */
    bool fartHit;           /* 0x13E0: the fart hit the player, so he lights it */
    boss_Fart *fart;        /* 0x13E4 */
    EntityHandle unknown_13E8;
    u8 pad13F0[0x1400 - 0x13F0];
    boss_RedBlows blows;    /* 0x1400 */
    f32 moveAngle;          /* 0x1438: radians to his direction, left or right */
    boss_HadouDan *wave;    /* 0x143C */
    EntityHandle waveHandle; /* 0x1440 */

    boss_Red();
    virtual ~boss_Red() throw();
    virtual void *query(u128 part);
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onKill();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void interact();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);

    virtual void onPlayerHurt();
    virtual void onPlayerBeaten();
    virtual void onInterrupt();
    virtual void onDamage(f32 power);
    virtual void onFlinch();
    virtual void onKnockDown();
    virtual void onMonkey1C();
    virtual void onCaught();
    virtual void followNet(u128 key, const WorldMatrix *net);
    virtual void *getProfile();
    virtual s32 getMonkeyValue04();
    virtual f32 getMonkeyValue08();
    virtual f32 getMonkeyValue0C();
    virtual void onMonkey14();
    virtual s32 getMonkeyValue18();
};

/* sizeof is 0x1450. */

inline boss_Energy::boss_Energy(boss_Red *owner)
{
    owner->energy.energy = 0.0f;
    owner->energy.full = 0.0f;
    owner->energy.before = 0.0f;
    owner->energy.isKept = false;
    owner->energy.name = 0;
}

inline boss_RedBlows::boss_RedBlows(boss_Red *owner)
{
    owner->blows.number = 0;
    owner->blows.hit = false;
    owner->blows.count = 0;
}

inline boss_FloatSlide::boss_FloatSlide(boss_Red *owner)
{
    owner->fireLight.value = 0.0f;
    owner->fireLight.time = 0.0f;
    owner->fireLight.target = 0.0f;
    owner->fireLight.speed = 0.0f;
}

inline boss_ColorFlash::boss_ColorFlash(boss_Red *owner)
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

inline boss_FloatSlide::boss_FloatSlide(boss_Fart *owner)
{
    owner->radius.value = 0.0f;
    owner->radius.time = 0.0f;
    owner->radius.target = 0.0f;
    owner->radius.speed = 0.0f;
}

struct boss_ManagerRed : boss_Manager {
    boss_Red *boss;         /* 0x5C */

    boss_ManagerRed(const Octaword &name);
    virtual ~boss_ManagerRed() throw() {}
#ifdef VERSION_SCPS_15096
    virtual void onDebugCircle();
    virtual void onDebugCross();
    virtual void onDebugTriangle();
#endif
};

extern "C" {
/* The letter of the stage: boss_RedStage. */
s32 boss_Red_getStage(void);
/* Creates the manager, except in boss5_d. */
boss_ManagerRed *boss_ManagerRed_create(const Octaword &name);
}

#endif
