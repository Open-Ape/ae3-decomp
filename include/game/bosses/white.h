#ifndef GAME_BOSSES_WHITE_H
#define GAME_BOSSES_WHITE_H

/*
 * The first boss: the white monkey (boss::White) in his mechanical dragon (boss::Dragon). The fight is against the dragon, which stands
 * at the far end of the stage and does not move. The monkey appears when the dragon is beaten, falls out and only waits for the net.
 *
 *   boss_ManagerWhite   creates the dragon and the cameras
 *   boss_Dragon         the lower part of the dragon; owns all of the following except boss_White
 *     boss_UFO          the upper part of the dragon, where the monkey sits; only a model
 *     boss_WindUpKey    two keys, left and right; they open during the breath and are the weak points
 *     boss_LaserWhite   the breath
 *     boss_FireBall     one ball for each far attack
 *     boss_Rock         rocks that fall when the dragon stamps; the bullets of the breath push them
 *   boss_White          the monkey
 */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/manager.h"
#include "game/bosses/white_parts.h"

/* A row of b_white_DragonParam.exdb. The names in the comments are the columns of the file. Row 0 is for the first fight, row 1 for
 * the second round of the game, the mode survival and game_mode 3 (boss_isRematch). */
struct boss_DragonParam {
    Octaword name;
    Octaword enemyName;         /* 0x20: enemy_name */
    f32 counterDamageLimit;     /* 0x40: CounterDamageLimit */
    f32 damageDisableTime;      /* 0x44: DamageDsableTime */
    f32 energy;                 /* 0x48: DragonStartHP */
    f32 startUpZMax;            /* 0x4C: DrgStartUpZMax */
    f32 startUpZMin;            /* 0x50: DrgStartUpZMin */
    f32 hitStopTime;            /* 0x54: HitStopTime */
    f32 laserColRadius;         /* 0x58: LaserColRadius */
    f32 laserMove[3];           /* 0x5C: LaserMove0, 1, 2 */
    f32 laserRadius;            /* 0x68: LaserRadius */
    f32 laserSpeed;             /* 0x6C: LaserSpeed */
    f32 quakeLevel;             /* 0x70: QuakeLevel; height of the shake of the camera when the dragon stamps */
    f32 rockGravity;            /* 0x74: RockGrabity; units per second squared */
    f32 rockHeightMax;          /* 0x78: RockHightMax; they appear between these two heights */
    f32 rockHeightMin;          /* 0x7C: RockHightMin */
    f32 rockIntervalX;          /* 0x80: RockIntervalX; distance of the three columns */
    f32 rockIntervalZ;          /* 0x84: RockIntervalZ; distance of the rows */
    f32 rockStartLine;          /* 0x88: RockStartLine; z of the first row */
    f32 rockTimeMax;            /* 0x8C: RockTimeMax; seconds of the fall */
    f32 rockTimeMin;            /* 0x90: RockTimeMin */
    f32 sneezeBlowDistance;     /* 0x94: SneezeBlowDistance; the sneeze blows the player away at any z below this one */
    f32 sneezeBlowRate;         /* 0x98: SneezeBlowRate; strength per unit of distance */
    f32 damageBlinking;         /* 0x9C: damageBlinking; seconds that the dragon blinks after a hit on a key */
    f32 dragMove[2];            /* 0xA0: drag_move0, drag_move1 */
    f32 fireColRadius;          /* 0xA8: fireColRadius; of a ball of fire, for hits */
    f32 fireErrorRate;          /* 0xAC: fireErrorRate; a ball aims up to this far beside the player */
    f32 fireGravity;            /* 0xB0: fireGravity */
    f32 fireRadius;             /* 0xB4: fireRadius; of the mark on the ground */
    f32 fireTime;               /* 0xB8: fireTime; seconds of the flight */
    f32 stageZMax;              /* 0xBC: stageZMax; the ends of the stage in the direction of the dragon */
    f32 stageZMin;              /* 0xC0: stageZMin */
    s32 attackNumMax;           /* 0xC4: attack_num_max */
    s32 attackNumMin;           /* 0xC8: attack_num_min */
    s32 initMode;               /* 0xCC: initmode */
};

/* A row of the tables b_white_DragonStonePutTbl.exdb and b_white_DragonStoneTbl.exdb: ten numbers T_00 to T_09. */
struct boss_IntRow {
    Octaword name;
    s32 value[12];              /* 0x20 */
};

struct boss_IntTable;
struct boss_FloatTable;

extern "C" {
/* The settings of the fight; written when the manager is created. */
extern boss_DragonParam *boss_dragonParam;
/* While it is not 0 every rock breaks. A new rock sets it back. */
extern u8 boss_rocksBreak;
extern s64 D_006A2F28;          /* counts the blows: Hit::serial */
void boss_IntTable_open(boss_IntTable **out, const char *file);
void boss_FloatTable_open(boss_FloatTable **out, const char *file);
}

struct boss_Dragon;

/* The upper part of the dragon (object "UFO"). It plays the same motions as the lower part and does nothing else. */
struct boss_UFO : boss_bossBase {
    MatrixMember place;         /* 0x130: a copy of the matrix of the dragon, from boss_Dragon::doUpdate */

    boss_UFO(u128 position, const Octaword &name);
    virtual ~boss_UFO() throw() {}
    virtual WorldMatrix getWorldMatrix() { return place; }
};

/* A key at the side of the dragon, as on a toy with a clockwork (objects "Left" and "Right"). It opens during the breath: then a hit on it counts
 * as a hit on the weak point of the dragon. */
struct boss_WindUpKey : boss_bossBase {
    MatrixMember place;         /* 0x130: the point of the dragon where it sits, from boss_Dragon::doUpdate */
    boss_Dragon *dragon;        /* 0x170: gets the hits */
    bool canBeHit;              /* 0x174: enters its shape */
    bool isOpen;                /* 0x175 */
    EffectHandle handle;        /* 0x178: never set */
    boss_Spin spin;             /* 0x17C */
    bool closesAfterSpin;       /* 0x190: plays "Close" as soon as it does not turn fast any more */
    boss_PaletteFade glow;      /* 0x194: meka_zenmai_o03, meka_zenmai_o04 */

    boss_WindUpKey(const Octaword &name, boss_Dragon *dragon);
    virtual ~boss_WindUpKey() throw() {}
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual WorldMatrix getWorldMatrix();
    virtual void doUpdate();
    virtual void doPreDraw();
};

/* sizeof is 0x1E0. */

/* The breath of the dragon (object "Laser"). It is the owner of the running effect and shoots a bullet "red_brath" every fifth frame. */
struct boss_LaserWhite : boss_bossBase {
    EffectHandle effect;        /* 0x124: fx_bs1_DragonBreath1 */
    Hit hit;                    /* 0x130: power 20, kind " blaze"; no function here reads it */

    boss_LaserWhite(const char *name, u128 position);
    virtual ~boss_LaserWhite() throw() {}
    virtual void onKill();
    virtual void doUpdate();
};

/* sizeof is 0x180. */

/* A rock that falls from above when the dragon stamps (object "Rock"). Hits while it falls. On the ground it blocks the way; bullets of the breath
 * push it away from the dragon and heat it, and it breaks beyond z = 680. */
enum boss_RockState {
    ROCK_FALLS = 0,
    ROCK_LIES = 1,
    ROCK_BROKEN = 2
};

struct boss_Rock : boss_bossBase {
    u128 velocity;              /* 0x130: units per second */
    f32 fallTime;               /* 0x140: seconds; nobody reads it */
    f32 maxHeight;              /* 0x144: nobody reads it */
    f32 unknown_148;            /* 0x148: 1 */
    boss_Sound fallSound;       /* 0x150 */
    boss_Sound landingSound;    /* 0x1D0 */
    boss_Effect heating;        /* 0x250: fx_bs1_DrgStoneHeating */
    bool isHot;                 /* 0x330: heating runs */
    f32 push;                   /* 0x334: 0 to 60, plus 10 for each bullet, loses a tenth in each frame; also its speed in units per second */

    /* column 0 to 2, x grows with it; row 0 is the nearest to the dragon */
    boss_Rock(s32 column, s32 row);
    virtual ~boss_Rock() throw() {}
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onKill();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void interact();
    virtual void doUpdate();
    virtual void doPreDraw();
};

/* sizeof is 0x340. */

/* A ball of fire that flies in a curve to the player (object "FireBall"). */
struct boss_FireBall : boss_bossBase {
    u128 velocity;              /* 0x130: units per second */
    boss_Dragon *dragon;        /* 0x140: it does not hit him */
    boss_Effect fire[3];        /* 0x150: fx_bs1_DrgFire, started at 0, 0.5 and 1 second */
    boss_Sound flySound;        /* 0x3F0 */
    boss_Sound burstSound;      /* 0x470 */

    boss_FireBall(u128 position, u128 target, boss_Dragon *dragon);
    virtual ~boss_FireBall() throw() {}
    virtual void onKill();
    virtual void interact();
    virtual void preDrawWithoutModel();
    virtual void doUpdate();
};

/* sizeof is 0x4F0. */

enum boss_WhiteState {
    WHITE_WAIT = 0,             /* stunned, waits for the net */
    WHITE_CAUGHT = 1,
    WHITE_FALL = 2              /* out of the dragon */
};

/* The monkey (object "White"). boss_Dragon creates him in its state DRAGON_DEATH. */
struct boss_White : boss_bossBase, boss_MonkeyPart {
    u128 velocity;              /* 0x130: units per second */
    u128 netOffset;             /* 0x140: from the net while it takes him along */
    MatrixMember unknown_150;   /* 0x150: constructed, not used */
    boss_HitHistory hits;       /* 0x190 */
    boss_Effect lamp;           /* 0x420: fx_ape_LampRed */
    boss_Sound damageVoice;     /* 0x500 */
    boss_Sound dizzySound;      /* 0x580 */
    boss_DizzyStars stars;      /* 0x600 */

    boss_White();
    virtual ~boss_White() throw() {}
    virtual void *query(u128 part);
    virtual void onKill();
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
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
};

/* sizeof is 0x6F0. */

/* The names are those of boss_Dragon::getStateName, translated. */
enum boss_DragonState {
    DRAGON_PREPARE = 0,         /* 準備中 */
    DRAGON_DEMO = 1,            /* デモ中: "demo running": cuts to the camera of the fight */
    DRAGON_WAIT = 2,            /* 待機中: stamps, and rocks or small enemies come */
    DRAGON_CLOSE_ATTACK = 3,    /* 近距離攻撃: a punch along the whole width of the stage */
    DRAGON_FAR_ATTACK = 4,      /* 遠距離攻撃: spits a ball of fire */
    DRAGON_BREATH = 5,          /* ブレス攻撃: the breath, which swings from side to side; the keys are open */
    DRAGON_OVERHEAT = 6,        /* オーバーヒート: after the breath: he lies there, shape 15 can be hit */
    DRAGON_DAMAGE_COUNTER = 7,  /* ダメージ->反撃: "damage -> counterattack": a sneeze, then the breath */
    DRAGON_DAMAGE_WAIT = 8,     /* ダメージ->待機: "damage -> wait": after a hit on a weak point */
    DRAGON_DAMAGE_DEATH = 9,    /* ダメージ->死亡: "damage -> death" */
    DRAGON_SMALL_DAMAGE = 10,   /* 小ダメージ */
    DRAGON_BIG_DAMAGE = 11,     /* 大ダメージ */
    DRAGON_COUNTER = 12,        /* 反撃: a sneeze, then DRAGON_WAIT */
    DRAGON_DEATH = 13,          /* 死亡処理: the picture goes white, the monkey appears */
    DRAGON_SNEEZE = 14,         /* クシャミ処理: a sneeze, then the breath */
    DRAGON_BEFORE_CLEAR = 15,   /* クリア前: only creates the monkey */
    DRAGON_TEST = 16            /* テスト: only drops rocks */
};

/* How boss_Dragon_shakeStage shakes the camera. */
enum boss_ShakeKind {
    SHAKE_STAMP = 0,            /* 1.5 seconds */
    SHAKE_PUNCH = 1,            /* 1 second */
    SHAKE_SMALL = 2,            /* not used */
    SHAKE_HEAD = 3              /* the head falls to the ground after the breath */
};

/* The dragon (object "Dragon"): the lower part of the model, the energy, and what decides the attacks. */
struct boss_Dragon : boss_bossBase, boss_HitListener, boss_PlayerListener {
    s32 attackCount;            /* 0x12C: drawn between attackNumMin and attackNumMax in each DRAGON_WAIT; nobody reads it */
    f32 quakeTime;              /* 0x130: seconds; while it runs the whole ground of the stage is a shape that pushes the player away */
    f32 timeSinceWait;          /* 0x134: seconds since the last DRAGON_WAIT; after 10 to 30 he sneezes and breathes fire */
    bool punches;               /* 0x138: interact hits along the fist once */
    bool isFirstTime;           /* 0x139: the flag boss_init of the game was not set when he was created; nobody reads it */
    boss_DemoEvent event;       /* 0x140 */
    boss_WindUpKey *leftKey;    /* 0x1A0 */
    boss_WindUpKey *rightKey;   /* 0x1A4 */
    boss_LaserWhite *laser;     /* 0x1A8: 0 except during the breath */
    boss_UFO *ufo;              /* 0x1AC */
    SceneryModel *wall;         /* 0x1B0: cam_wall, keeps the player in the stage; removed at the end */

    boss_Effect breath;         /* 0x1C0: fx_bs1_DrgBreath */
    boss_Effect breathStart;    /* 0x2A0: fx_bs1_DrgBreathPre */
    boss_Effect unused1;        /* 0x380: this and the other two never get a name */
    boss_Effect unused2;        /* 0x460 */
    boss_Effect stampDust;      /* 0x540: fx_bs1_DrgFumi1 */
    boss_Effect unused3;        /* 0x620 */
    boss_Effect downDust;       /* 0x700: fx_bs1_DrgDown */
    boss_Effect headDust;       /* 0x7E0: fx_bs1_DrgDown at a place of its own */
    boss_Effect fireStart;      /* 0x8C0: fx_bs1_DrgFireSt */
    boss_Effect fireMuzzle;     /* 0x9A0: fx_bs1_DrgFireMzl */
    boss_Effect sneezeWind;     /* 0xA80: fx_bs1_DrgKushami */
    boss_Effect punchDust;      /* 0xB60: fx_bs1_DrgFumi2, at the fist */

    /* Voices and sounds: the names in the comments. Of those with "not used" no function starts one. */
    boss_Sound sound8090;       /* 0xC40: BOS8090, started when the dragon is created */
    boss_Sound fireVoice;       /* 0xCC0: BOS8001 */
    boss_Sound punchVoice1;     /* 0xD40: BOS8003 */
    boss_Sound stampVoice;      /* 0xDC0: BOS8004 */
    boss_Sound breathVoice;     /* 0xE40: BOS8005 */
    boss_Sound sound8007;       /* 0xEC0: BOS8007, not used */
    boss_Sound punchVoice2;     /* 0xF40: BOS8008 */
    boss_Sound painVoice1;      /* 0xFC0: BOS8009 */
    boss_Sound painVoice2;      /* 0x1040: BOS8010 */
    boss_Sound strongPainVoice1; /* 0x10C0: BOS8011 */
    boss_Sound strongPainVoice2; /* 0x1140: BOS8012 */
    boss_Sound overheatVoice;   /* 0x11C0: BOS8013 */
    boss_Sound strongPainVoice3; /* 0x1240: BOS8014 */
    boss_Sound deathVoice;      /* 0x12C0: BOS8015 */
    boss_Sound sneezeVoice;     /* 0x1340: BOS8016 */
    boss_Sound sneezeVoiceEnd;  /* 0x13C0: BOS8017 */
    boss_Sound laughVoice1;     /* 0x1440: BOS8018 */
    boss_Sound laughVoice2;     /* 0x14C0: BOS8019 */
    boss_Sound laughVoice3;     /* 0x1540: BOS8020 */
    boss_Sound sound8021;       /* 0x15C0: BOS8021, not used */
    boss_Sound sound8022;       /* 0x1640: BOS8022, not used */
    boss_Sound overheatStartVoice; /* 0x16C0: BOS8023 */
    boss_Sound whiteoutVoice;   /* 0x1740: BOS8024 */
    boss_Sound sound8025;       /* 0x17C0: BOS8025, not used */
    boss_Sound beatenVoice1;    /* 0x1840: BOS8026 */
    boss_Sound beatenVoice2;    /* 0x18C0: BOS8027 */
    boss_Sound sound8028;       /* 0x1940: BOS8028, not used */
    boss_Sound sound8030;       /* 0x19C0: BOS8030, not used; boss_White has its own */
    boss_Sound sound8031;       /* 0x1A40: BOS8031, not used */
    boss_Sound moveSound;       /* 0x1AC0: BOS8100, begins with the motions Quake, Fire and Breth, and when he gets up after a hit */
    boss_Sound stampSound;      /* 0x1B40: BOS8101, 0.8 seconds into the stamp and when the punch lands */
    boss_Sound quakeSound;    /* 0x1BC0: BOS8102, when the stamp lands */
    boss_Sound sound8103;       /* 0x1C40: BOS8103, not used; boss_Rock has its own */
    boss_Sound sound8104;       /* 0x1CC0: BOS8104, not used; boss_Rock has its own */
    boss_Sound breathTurnSound; /* 0x1D40: BOS8105 */
    boss_Sound breathSound;     /* 0x1DC0: BOS8106 */
    boss_Sound breathEndSound;  /* 0x1E40: BOS8107 */
    boss_Sound overheatSound;   /* 0x1EC0: BOS8108 */
    boss_Sound overheatEndSound; /* 0x1F40: BOS8109 */
    boss_Sound sound8110;       /* 0x1FC0: BOS8110, not used; boss_FireBall has its own */
    boss_Sound sound8111;       /* 0x2040: BOS8111, not used; boss_FireBall has its own */
    boss_Sound hitSound;        /* 0x20C0: BOS8112 */
    boss_Sound bodySound;        /* 0x2140: BOS8113, after a hit and when the head falls to the ground */
    boss_Sound explosionSound;  /* 0x21C0: BOS8114 */
    boss_Sound sneezeSound;     /* 0x2240: whi_kushami */
    boss_Sound noDamageSound;   /* 0x22C0: COM3_NonDamageL */

    boss_CameraShake shake;     /* 0x2340 */
    boss_Energy energy;         /* 0x238C: kept under the name dragonHP */
    boss_ColorFlash flash;      /* 0x23B0 */
    boss_HitReaction reaction;  /* 0x23F0 */
    boss_IntTable *rockPlaces;  /* 0x2410: b_white_DragonStonePutTbl.exdb */
    boss_IntTable *rockCounts;  /* 0x2414: b_white_DragonStoneTbl.exdb */
    boss_FloatTable *waitTimes; /* 0x2418: b_white_DragonWaitTbl.exdb */
    boss_FloatTable *overheatTimes; /* 0x241C: b_white_DragonOverHeatTime.exdb */
    boss_FloatTable *breathTimes; /* 0x2420: b_white_DragonBreathTime.exdb */
    boss_HitHistory hits;       /* 0x2430 */
    void *resistances;          /* 0x26C0: how each kind of hit works on him, table "boss1"; not used */
    boss_PlayerEnergy playerEnergy; /* 0x26C4 */

    boss_Dragon(const Octaword &name);
    virtual ~boss_Dragon() throw();
    virtual bool getMatrix(u128 point, Matrix *out);
    virtual void onTouch(Entity *other, s32 otherShape, s32 shape, u128 point);
    virtual s32 onHit(Entity *source, s32 shape, const Hit *hit);
    virtual void interact();
    virtual void doUpdate();
    virtual void doPreDraw();
    virtual const char *getStateName(s32 state);

    virtual void onDamage(f32 power);
    virtual void onInterrupt();
    virtual void onPlayerHurt();
    virtual void onPlayerBeaten();
};

/* sizeof is 0x26D0. */

/* matching device: these three get the owner and reach their own fields through it, for the addresses in the constructor of the owner. */
inline boss_Energy::boss_Energy(boss_Dragon *owner)
{
    owner->energy.energy = 0.0f;
    owner->energy.full = 0.0f;
    owner->energy.before = 0.0f;
    owner->energy.isKept = false;
    owner->energy.name = 0;
}

inline boss_ColorFlash::boss_ColorFlash(boss_Dragon *owner)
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

inline boss_Spin::boss_Spin(boss_WindUpKey *owner)
{
    owner->spin.state = 0;
    owner->spin.angle = 0.0f;
    owner->spin.scale = 1.0f;
    owner->spin.pulse = 0.0f;
    owner->spin.time = 0.0f;
}

/* The manager of the first boss (object "whiteManager"). */
struct boss_ManagerWhite : boss_Manager {
    void **paramTable;          /* 0x5C: b_white_DragonParam.exdb */
    boss_Dragon *dragon;        /* 0x60 */

    boss_ManagerWhite();        /* not defined: boss_ManagerWhite_create */
    virtual ~boss_ManagerWhite() throw() {}
    virtual void update();
    virtual void onDebugCross();
};

extern "C" boss_ManagerWhite *boss_ManagerWhite_create(const Octaword &name);

#endif
