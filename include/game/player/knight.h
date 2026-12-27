#ifndef GAME_PLAYER_KNIGHT_H
#define GAME_PLAYER_KNIGHT_H

/*
 * The costume Fantasy Knight ("knt"): a sword, a shield that comes up by itself, and a cloak.
 *
 * What the knight can do, and the class for it (the names in brackets are the original names of the actions):
 *
 *   right stick, standing      KnightSwing for the boy, KnightGirlSwing for the girl ("StandSwing")
 *   once more during that      KnightSecondSwing ("StandSwing2")
 *   right stick in the air     KnightJumpSwing ("JumpSwing")
 *   right stick, lying         KnightLyingSwing ("LieSwing")
 *   right stick turned round   KnightTornado ("Tornado"): spins as long as the stick turns, then an explosion
 *   the button for catching    KnightCatch ("Getyou"): catches up to four monkeys around the player
 *   nothing: standing, going   the shield blocks hits from the front: KnightGuard ("Guard")
 *
 * How much a hit takes comes from the knight's row in costumeconfig.exdb: damage_std1 and damage_std2 for the two swings,
 * damage_jp1 in the air, damage_cr1 lying. The explosion of the Tornado takes what its own kind (knt_exp_s, _m, _l) says.
 *
 * All frames are frames of the player's motion, 60 per second.
 */

#define HIT_SPHERES_ATTRIBUTE __attribute__((noinline))
#include "game/gadgets/net.h"
#include "game/player/costume_base.h"
#include "game/player/matrix.h"
#include "game/player/stick_counter.h"
#include "voice_line.h"

struct KnightCostume;

/* The sword. It grows during a hit, and an effect can sit at its tip. */
struct KnightSword : Gadget {
    bool leftBehind;                /* 0x80: the model does not follow the hand: after the explosion of the boy's Tornado */
    HitSpheres spheres;             /* 0x84: two, at the hilt and at the tip */
    u128 hiltOffset, tipOffset;     /* 0xA0: moves the spheres; every attack sets them to 0 */
    f32 hitRadius;                  /* 0xC0: of the spheres */
    f32 growth;                     /* 0xC4: 0 normal; 1: 2.5 times as long and 1.4 times as wide. Fades by 10% per frame */
    EffectHandle effect;            /* 0xC8 */
    bool effectOnGround;            /* 0xCC: the effect stays at the height of the player's feet */
    u128 effectPlace;               /* 0xD0 */
    WorldPoint trail[2];            /* 0xE0: the line that draws the white trail: 0.8 and 1.8 times the blade */
    bool spheresPlaced;             /* 0x100: the attack moves the spheres, not the model of the sword */

    inline KnightSword(PlayerBody *owner);
    inline virtual ~KnightSword();
    virtual void onSelect() { growth = 0.0f; }
    virtual void attach();
    virtual void onInteract();
    virtual void onUpdate();
    virtual void setModelVisible(bool visible) { ModelNode_setShown(model, visible); }

    void placeHitPoints();
    inline void startEffect(f32 size);
};                                  /* 0x110 */

/* The shield of light that the girl holds in front of her. The boy's shield is a part of his model. */
struct KnightShield : ModelHolder {
    KnightCostume *knight;          /* 0x6C */
    Tween size;                     /* 0x70 */
    f32 time;                       /* 0x88: seconds since it appeared, for the pulse */
    bool shown;                     /* 0x8C */

    inline KnightShield(KnightCostume *costume, bool isShown);
    virtual void preDraw();
    virtual void update();

    /* matching device: always_inline because they are too long for the compiler. The answer to `shown` is a parameter. */
    inline void show(bool on) __attribute__((always_inline));
    inline void hide(bool on) __attribute__((always_inline));
};                                  /* 0x90 */

/* The models that belong to the costume. */
struct KnightModels {
    ModelHolder *body;
    KnightShield *shield;           /* 0 for the boy */

    inline KnightModels() NOT_INLINED;
    inline ~KnightModels() NOT_INLINED;
};

struct KnightCostume : Costume {
    KnightModels models;            /* 0x30 */
    /* 0x40: how long and how often the right stick turns. It counts one whenever the stick has moved more than 90 degrees away
     * from where it was at the last count, unless it jumped to the other side; `value` is the time in seconds. */
    StickCounter spin;
    bool shieldShown;               /* 0x80 */
    bool caughtInAir;               /* 0x81: only one catch in each jump */

    KnightCostume(PlayerBody *owner);
    virtual ~KnightCostume();

    void setUpChains();
    static f32 getGuardLimit(s32 strong);
    u8 isGuarding();
    s32 blocks(s32 strong, const Hit *hit, s32 always);
    inline void showShield(bool on) __attribute__((always_inline));
    inline void hideShield(bool on) __attribute__((always_inline));
    StickCounter *getSpin() { return &spin; }

    /* The right stick has made a whole turn on the ground: the Tornado can begin. */
    u8 mayTornado() const { return spin.pushes >= 4 && player->air == 0; }
};                                  /* 0x90 */

struct KnightAction : CostumeAction {
    KnightCostume *knight;          /* 0x38: the same as costume */

    KnightAction(PlayerBody *owner, KnightCostume *worn) : CostumeAction(owner, worn), knight((KnightCostume *)costume) {}
    virtual void preDraw();
    virtual void onPutOn();
    virtual PlayerState *chooseAttack();
    virtual s32 takeHit(Entity *source, s32 shape, const Hit *hit, s32 *answer);

    PlayerState *getAttack();
    inline void updateShield() NOT_INLINED;
};                                  /* 0x40 */

/* The first swing of the boy. The sword begins to hit in frame 22. */
struct KnightSwing : SwingAction {
    KnightCostume *knight;          /* 0x168 */
    bool hitsOver;                  /* 0x16C: frame 31 is over; nothing here reads it */
    bool nextWanted;                /* 0x16D: the player has asked for the second swing */
    bool shaken;                    /* 0x16E */
    bool stepped;                   /* 0x16F: the step forwards has begun */
    bool stood;                     /* 0x170: the player stood still when the swing began; nothing here reads it */
    s32 unknown_174;
    f32 unknown_178;                /* 0x178: goes up to 10, down to -10 and back between frames 21 and 34; nothing here reads it */

    inline KnightSwing(KnightCostume *worn);
    inline virtual ~KnightSwing();
    virtual void beginSwing();
    virtual PlayerState *updateSwing();
};                                  /* 0x180 */

/* The first swing of the girl: the light of the sword flies around her in a wide bow and hits everything that it meets. */
struct KnightGirlSwing : SwingAction {
    KnightCostume *knight;          /* 0x168 */
    bool hitsOver;                  /* 0x16C: nothing here sets the first, third and fourth one */
    bool nextWanted;                /* 0x16D: the player has asked for the second swing */
    bool shaken;
    bool stepped;
    s32 stood;                     /* 0x170 */
    f32 unknown_174;
    s32 updatesToHit;               /* 0x178: counts down; at 0 the light starts */
    Tween angle;                    /* 0x17C: of the light around the player, radians: -140 to 120 degrees in 0.4 seconds */
    Tween fall;                     /* 0x194: 0 to 1 in 0.35 seconds: the light goes up and comes nearer */
    EffectNumber unknown_1AC;
    u128 lightPlace;                /* 0x1B0 */

    KnightGirlSwing(KnightCostume *worn);
    virtual ~KnightGirlSwing();
    virtual void beginSwing();
    virtual PlayerState *updateSwing();
};                                  /* 0x1C0 */

/* The second swing: from above, with a step forwards. */
struct KnightSecondSwing : SwingAction {
    bool shaken;                    /* 0x168 */
    bool unknown_169;
    bool stepped;                   /* 0x16A */
    f32 unknown_16C;                /* 0x16C: goes up to 6, down to -6 and back; nothing here reads it */

    KnightSecondSwing(KnightCostume *worn);
    virtual ~KnightSecondSwing();
    virtual void beginSwing();
    virtual PlayerState *updateSwing();
};                                  /* 0x170 */

struct KnightJumpSwing : SwingAction {
    KnightCostume *knight;          /* 0x168 */

    inline KnightJumpSwing(KnightCostume *worn);
    virtual void beginSwing();
    virtual PlayerState *updateSwing();
    virtual PlayerState *land();
};                                  /* 0x170 */

struct KnightLyingSwing : SwingAction {
    inline KnightLyingSwing(KnightCostume *worn);
    virtual void beginSwing();
    virtual PlayerState *updateSwing();
};                                  /* 0x170 */

/*
 * The charged spin. Its steps: begin, spin (as long as the right stick turns), beginStrike, strike (the sword comes down),
 * explode, recover. The longer the spin, the bigger the explosion.
 */
struct KnightTornado : PlayerState {
    KnightCostume *knight;                  /* 0x2C */
    PlayerState *(KnightTornado::*step)();  /* 0x30 */
    Vector direction;                       /* 0x40: of the strike: where the left stick points to, or where the player looks */
    s64 serial;                             /* 0x50: number of the hits of this turn */
    s32 power;                              /* 0x58: of the explosion, 1 to 3; during the spin one less */
    s32 lastTurn;                           /* 0x5C: number of the turn that had its sound */
    f32 unknown_60;                         /* 0x60: goes up and down once during the strike; nothing here reads it */
    f32 time;                               /* 0x64: seconds of the spin */

    inline KnightTornado(KnightCostume *worn);
    inline virtual ~KnightTornado();
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *spin();
    PlayerState *beginStrike();
    PlayerState *strike();
    PlayerState *explode();
    PlayerState *recover();
};                                  /* 0x70 */

/* Takes over the camera of the player for a while. */
struct PlayerCamera {
    const char *name;               /* 0x04: "PlayerBody" */
    s32 priority;                   /* 0x08: probably */

    PlayerCamera(s32 number);
    virtual s32 virtual_00();       /* returns 1 */
    virtual void begin();           /* 0x04: keeps the camera as it is now */
    virtual void update();          /* 0x08: calls the next one with the camera */
    virtual void virtual_0C(FollowCamera *camera);
    virtual ~PlayerCamera();                    /* 0x10, 0x14 */
    virtual void aim(FollowCamera *camera) = 0; /* 0x18 */
};

struct KnightGuard;

/* The camera while the knight blocks: it stays as it is. */
struct KnightGuardCamera : PlayerCamera {
    KnightGuard *guard;             /* 0x0C */

    KnightGuardCamera() : PlayerCamera(300) {}
    virtual void aim(FollowCamera *camera) {}
};

/*
 * A hit was blocked. For 0.6 seconds the shield stays up; a strong hit pushes the player back while sparks fly. During that the
 * left stick makes the player walk slowly with the shield in front.
 */
struct KnightGuard : PlayerState {
    KnightCostume *knight;          /* 0x2C */
    PlayerState *(KnightGuard::*step)(); /* 0x30: begin, hold, beginWalk, walk */
    Vector hitDirection;            /* 0x40: where the hit flew to */
    s32 updatesLeft;                /* 0x50 */
    s32 updatesToSpark;             /* 0x54: counts down */
    s32 strong;                     /* 0x58: 1: the hit would have thrown the player ("blown") */
    s32 unknown_5C;
    EffectHandle fire, sparks;      /* 0x60: updated, but nothing here starts them */
    KnightGuardCamera camera;       /* 0x68 */

    inline KnightGuard(KnightCostume *worn, s32 isStrong, u128 direction) NOT_INLINED;
    virtual ~KnightGuard();
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *hold();
    PlayerState *slide();
    PlayerState *beginWalk();
    PlayerState *walk();
    void updateSparks();
};                                  /* 0x80 */

/* The catch: a ring of light around the player. In the air the player jumps up once more. */
struct KnightCatch : CatchAction {
    KnightCostume *knight;          /* 0x194 */
    u8 inAir;                       /* 0x198 */
    bool unknown_199;               /* 0x199: true until something is caught */
    s32 updatesToSearch;            /* 0x19C: counts down; at 0 the monkeys are looked for */
    s32 updatesToRing;              /* 0x1A0: counts down; at 0 the ring appears */

    inline KnightCatch(KnightCostume *worn);
    virtual void beginApproach();
    virtual s32 updateApproach();
    virtual void beginStrike();
    virtual s32 updateStrike();
    virtual void beginSuccess();
    virtual void updateSuccess(s32 stage, f32 left);
    virtual void aimSuccess(FollowCamera *camera);
    virtual void beginRelease();
    virtual PlayerState *updateRelease();
    virtual void aimRelease(FollowCamera *camera) {}
    virtual void beginFailure() {}
    virtual PlayerState *updateFailure() { return 0; }
};                                  /* 0x1B0 */

/* What a hit does to the player: the answer of takeHit. */
enum HitReaction {
    REACTION_BLOCKED = 3
};

/* The table of what each kind of hit does to whom. */
struct HitKind {
    u128 name;
    bool canBeBlocked;              /* 0x10 */
};

/* How many color steps a flash has (boss_ColorFlash_start). */
struct ColorStep;

/* The same functions as in the player's own headers, with other types of the arguments. */
s32 playerFile_hasPart(const simd::Octaword *name, s32 from, const char *text) asm("playerFile_hasPart");  /* the text stands in the name at this place */
void ModelHolder_runPreDraw(ModelHolder *) asm("ModelHolder_runPreDraw");          /* before it is drawn */
void ModelHolder_runUpdate(ModelHolder *) asm("ModelHolder_runUpdate");          /* its update */

extern "C" {
extern KnightSword *theKnightSword;         /* the sword, or 0 */
extern const f32 knightSpinSeconds[3];      /* 0.75, 1.5, 2.5: the levels of the Tornado */
extern s64 D_006A2F28;                      /* number of the next hit */

PlayerState *KnightTornado_create(KnightCostume *knight);
PlayerState *KnightSwing_create(KnightCostume *knight);
PlayerState *KnightAction_createSwing(KnightCostume *knight);
PlayerState *KnightSecondSwing_create(KnightCostume *knight);
PlayerState *KnightJumpSwing_create(KnightCostume *knight);
PlayerState *KnightLyingSwing_create(KnightCostume *knight);
PlayerState *KnightGuard_create(KnightCostume *knight, s32 strong, u128 direction);
PlayerState *KnightCatch_create(KnightCostume *knight);

s32 StickCounter_getLevel(const StickCounter *);       /* the level that is reached, -1: none */
/* The player */
void PlayerBody_turnToLeft(PlayerBody *, f32 speed);    /* turns the player to the left stick, radians per second */
void PlayerBody_accelerate(PlayerBody *, f32 speed, f32 change);    /* moves the player along the left stick */
void PlayerBody_stopPush(PlayerBody *);               /* the player stands still, and a turn ends */
void PlayerBody_slowDown(PlayerBody *, f32 change);   /* the player comes to a stop along the ground */
f32 PlayerBody_getLeftLength(PlayerBody *);                /* how far the left stick is pushed, as a speed */
void PlayerBody_bounce(PlayerBody *, f32 rise);     /* throws the player up, and forwards at 12 units per second */
s32 PlayerBody_lookAt(PlayerBody *, Vector point);  /* the player looks at a point */
void PlayerBody_startHitStop(PlayerBody *, s32 frames);
void PlayerEffects_playShieldHit(PlayerEffects *voice, u128 point, u128 direction);    /* sparks and sound of a hit on the shield, and a flash */
void PlayerEffects_vibrate(PlayerEffects *voice, s32 kind, f32 strength);    /* the pad shakes, probably */
PlayerState *PlayerStand_create(PlayerBody *, s32 blendFrames);   /* Stand */
/* Motions */
void MotionPart_constructBetweenFrames(PlainMotionPart *part, f32 direction, f32 firstFrame, f32 lastFrame);
/* The model */
void Model_setTint(ModelObject *, u128 color, f32);
const ColorStep *colorFlash_getWhiteKeys();           /* the colors of a hit */
void boss_ColorFlash_start(void *colors, const ColorStep *steps, f32 speed, f32 strength);
s32 playerFile_makePlayer(simd::Octaword *name, s32 costume, s32);
/* Effects */
void EffectHandle_remove(EffectNumber *);         /* ends it at once */
/* The picture */
void screenDarkness_start(f32 seconds, f32 strength);
void cameraPunch_start(f32, f32, f32);
void screen_setShare(s64 brightness);         /* 128 is normal */
void screen_doNothingWithNumber(f32);                    /* does nothing in this version */
/* Hits */
void *findDamageReceiver(const simd::Octaword *who);
const u128 *DamageReceiver_getReaction(void *reactions, const Hit *);  /* the name of what this hit does */
const HitKind *findHitKind(u128 kind);
/* Numbers of a vector */
u128 simd_withW(u128 v, f32 w);          /* v with another w */
u128 multiplyMatrixVector(const Matrix *, u128 point);     /* the point, moved by the matrix */
}

extern const Name32 EXPLOSION, SHIELD;

/* Names of actions. matching device: they are written as constants where they are used, not as variables; so each one takes its
 * place among the constants of the function. */
#define GIRL_SWING ((Name16){"StandSwing"})
#define SECOND_SWING ((Name16){"StandSwing2"})
#define JUMP_SWING ((Name16){"JumpSwing"})
#define LYING_SWING ((Name16){"LieSwing"})
#define GUARD ((Name16){"Guard"})
#define BLOWN ((Name16){"blown"})

/* The rest of this file is the functions that the original had inside the classes. */

/* A motion of the player from its first to its last frame. */
static inline void playMotion(PlayerBody *player, const char *name, s32 blendFrames, f32 rate)
{
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, name);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, blendFrames, rate)->newest->tracks[0].once = 1;
}

/* The normal way of the sword: the two spheres at the hilt and at the tip, with a radius of 6. */
static inline void resetSpheres()
{
    theKnightSword->hitRadius = 6.0f;
    theKnightSword->tipOffset = 0;
    theKnightSword->hiltOffset = 0;
}

/* The place of a joint of the player's model. */
static inline const u128 &jointPlace(const PlayerBody *player, s32 joint)
{
    return ((const Matrix *)&player->joints[joint])->row[3];
}

/* A place in front of the player: halfway between the hand and the point where the shield is held, where the player will be in
 * the next frame. */
static inline u128 shieldPlace(PlayerBody *player)
{
    Vector point = (Vector)multiplyMatrixVector((Matrix *)PlayerBody_getModelMatrix(player), (u128)simd_Vector_make(2.5f, 13.0f, 8.0f, 1.0f));
    f32 up = player->mover.velocity.height.value;
    Vector way = (Vector)Vector_withHeight(player->mover.velocity.flat.value, up);
    way = scale(way, player->frameTime);
    point = add(point, way);
    Vector hand = scale((Vector)jointPlace(player, 7), 0.5f);
    point = scale(point, 0.5f);
    point = add(point, hand);
    return simd_withW((u128)point, 1.0f);
}

/* The size of the shield is 1 from the start and pulses by a tenth. */
inline void KnightShield::update()
{
    Tween_update(&size);
    if (shown)
        time += game_pictureTime;
    else
        time = 0.0f;
}

/* Grows from its size now to 1 in 0.3 seconds. */
inline void KnightShield::show(bool on)
{
    ModelHolder_setShown(this, true);
    START_TWEEN(size, size.value, 1.0f, 0.3f, easeOut);
    time = 0.0f;
    shown = on;
}

/* Shrinks to 0. */
inline void KnightShield::hide(bool on)
{
    f32 zero = 0.0f;
    f32 seconds = 0.3f;
    size.start = size.value;
    shown = on;
    size.time = zero;
    size.curve = easeOut;
    size.end = zero;
    size.duration = seconds;
    size.time = lesser(zero, seconds);
}

inline void KnightCostume::showShield(bool on)
{
    KnightShield *shield = models.shield;
    if (shield && !shieldShown) {
        shieldShown = on;
        shield->show(on);
    }
}

inline void KnightCostume::hideShield(bool on)
{
    KnightShield *shield = models.shield;
    if (shield && shieldShown) {
        shieldShown = on;
        shield->hide(on);
    }
}

/* Makes an object at a place that is there already. */
inline void *operator new(unsigned int, void *place) { return place; }

/* An empty name. */
static inline simd::Octaword noName()
{
    simd::Octaword none;
    none.lo = 0;
    none.hi = 0;
    return none;
}

inline KnightShield::KnightShield(KnightCostume *costume, bool isShown)
    : ModelHolder(Octaword_fromText("gm_g_knt_grd"), noName(), 0), knight(costume), shown(isShown)
{
    CLEAR_TWEEN(size);
}

inline KnightCostume::KnightCostume(PlayerBody *owner)
    : Costume(owner, 1)
{
    spin.value = 0.0f;
    spin.levels = 3;
    spin.levelStart = knightSpinSeconds;
    spin.quietTime = 0.0f;
    spin.pushes = 0;
    spin.sincePush = 0.0f;
    spin.longestPause = 0.3f;
    spin.mode = 0;
    spin.direction = 0;
    shieldShown = false;
    caughtInAir = false;
    spin.methods = &StickCounter_table;    /* matching device: the table of functions is written after the numbers */
    simd::Octaword name;
    playerFile_makePlayer(&name, COSTUME_KNIGHT, 0);
    simd::Octaword file = name;
    models.body = loadModel(&file);
    PlayerBody_setHold(owner, 0);
    gadgets.items[0] = new KnightSword(owner);
    s32 hero = player_getCharacter();
    if (hero == 1) {
        models.shield = new KnightShield(this, hero);
        showShield(hero);
    }
}

/* The number for the hits of a new turn. */
static inline s64 nextSerial() { return D_006A2F28++; }

/* The sword goes back into the hand. */
inline KnightTornado::~KnightTornado()
{
    if (theKnightSword)
        theKnightSword->leftBehind = false;
}

/* Slides to a stop and lifts the sword. The turns that the stick has already made do not count. */
inline PlayerState *KnightTornado::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = STATE_KEEPS_LANDING | STATE_NO_GADGET | STATE_KEEPS_COSTUME;
    player->action = ACTION_ATTACK;
    knight->spin.value = 0.0f;
    knight->getSpin()->reset();
    PlayerBody_startSlide(player, -156.0f);
    theKnightSword->leftBehind = false;
    serial = nextSerial();
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "atk_s_03");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 0, 1.5f);
    PlayerEffects_say(&player->effects, VOICE_LINE(46));
    step = &KnightTornado::spin;
    return PlayerState_updateAll(this);
}

static inline s32 atLeast(s32 value, s32 least)
{
    /* matching device: the maximum of packed words, one instruction. */
    s128 packed;
    __asm__("pmaxw %0,%1,%2" : "=r"(packed) : "r"(value), "r"(least));
    __asm__("sll %0,%1,0" : "=r"(value) : "r"(packed));
    return value;
}

/* The effect "fx_pl_knt_magic1" at the tip of the sword, for 30 frames. */
inline void KnightSword::startEffect(f32 size)
{
    u128 *place = &effectPlace;
    effectOnGround = false;
    *place = spheres.spheres[1]->center;
    EffectNumber started;
    simd::Octaword name = Octaword_fromText("fx_pl_knt_magic1");
    effects_playScaled(&started, &name, (VectorWords)effectPlace, (VectorWords)simd_Vector_make(size, size, size, 0.0f));
    (EffectNumber &)effect = started;
    EffectHandle_following(&effect)->position = place;
    EffectAnchor *anchor = EffectHandle_following(&effect);
    anchor->frames = 30;
    anchor->unknown_04 = 0;
}

/* The player turns, faster and faster: the motion starts at 1.5 times its speed and gets to 3.5 times after 60 turns of the
 * stick. Every 12 turns make a sound and new hits. It ends after 2.5 seconds, when the stick rests for 10 frames and at least
 * 0.75 seconds are over, or after 0.75 seconds if the stick has not turned at all. The player can jump out of it. */
inline PlayerState *KnightTornado::spin()
{
    PlayerBody *player = this->body;
    StickCounter *stick = &knight->spin;
    time += game_pictureTime;
    power = atLeast(StickCounter_getLevel(stick), 0);
    if (PlayerBody_hasInput(player, INPUT_MOVE)) {
        PlayerBody_turnToLeft(player, 600.0f * DEGREE);
        direction = (Vector)PlayerBody_getLeftDirection(player);
    } else {
        (u128 &)direction = (const u128 &)player->mover.facing;
    }
    f32 rate = lesser(stick->pushes * 0.0333333313f, 2.0f) + 1.5f;
    playedMotion(player)->speed = rate;
    s32 turns = stick->pushes;
    if (lastTurn < turns && turns % 12 == 3) {
        lastTurn = turns;
        serial = nextSerial();
        theKnightSword->startEffect(rate * 0.5f);
        PlayerEffects_playSound(&player->effects, "COM3_Sword_Turn1");
    }
    if (power >= 2 || (stick->pushes == 0 && time >= knightSpinSeconds[0])
        || (power >= 0 && stick->quietTime >= game_pictureTime * 10.0f)) {
        power++;
        step = &KnightTornado::beginStrike;
        return PlayerState_updateAll(this);
    }
    StateRequest next;
    next.flags = REQUEST_JUMP;
    next.frame = -1.0f;
    next.blendFrames = 10;
    return playerState_createFromInput(player, next);
}

/* The sword goes up for the strike, and the player moves back a little, more after a longer spin. */
inline PlayerState *KnightTornado::beginStrike()
{
    PlayerBody *player = this->body;
    PlayerBody_startPush(player, direction, easeOut, power * -4.0f, 0.3f);
    Heading_turnTo(&player->mover.facing, (u128)direction, 600.0f * DEGREE);
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "atk_s_04");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 3, 1.5f)->newest->tracks[0].once = 1;
    screenGhost_start(1.2f, 0.4f);
    screenDarkness_start(1.2f, 0.6f);
    theKnightSword->startEffect(1.5f);
    PlayerEffects_playSound(&player->effects, "COM3_Sword_Swing_Down1");
    step = &KnightTornado::strike;
    return PlayerState_updateAll(this);
}

/* The sword comes down; from frame 16 on at normal speed. */
inline PlayerState *KnightTornado::strike()
{
    PlayerBody *player = this->body;
    f32 frame = PlayerBody_getMotionFrame(player);
    if (frame >= 16.0f)
        playedMotion(player)->speed = 1.0f;
    /* matching device: the rate is written before the next test. */
    asm volatile("" : : : "memory");
    if (frame >= 0.0f && frame <= 18.0f) {
        f32 wave = fastSin(frame / 18.0f * (2.0f * PI));
        unknown_60 = power * wave * 7.0f;
    } else {
        unknown_60 = 0.0f;
    }
    if (PlayerBody_isMotionOver(player)) {
        step = &KnightTornado::explode;
        return PlayerState_updateAll(this);
    }
    return 0;
}

/* (0, 1, 0) */
static inline u128 upwards()
{
    Vector v = __builtin_mips5900_vsub(13, vf0, vf0, v);
    v = __builtin_mips5900_vaddbc(2, vf0, vf0, 8, v);
    return (u128)v;
}

/* matching device: a copy through one member of a union takes its place among the vector operations. */
struct ExplosionName {
    union { char text[32]; u128 words[2]; };

    ExplosionName(const ExplosionName &from) { words[0] = from.words[0]; words[1] = from.words[1]; }
    operator const simd::Octaword &() const { return *(const simd::Octaword *)words; }
};

/* The explosion, 7 units in front of the player: small, middle or large. It hits the monkeys, not the sword. */
inline PlayerState *KnightTornado::explode()
{
    PlayerBody *player = this->body;
    const char *kind = power < 2 ? "knt_exp_s" : power == 2 ? "knt_exp_m" : "knt_exp_l";
    Vector ahead = scale((Vector)player->mover.facing, 7.0f);
    Vector place = add((Vector)withY(player->mover.position.flat.value, player->mover.position.height.value), ahead);
    u128 up = upwards();
    Entity *from = (Entity *)currentPlayer;
    Exploade_create(ExplosionName((const ExplosionName &)EXPLOSION), kind, (u128)place, up, from);
    PlayerEffects *voice = &player->effects;
    PlayerEffects_playSound(voice, "COM3_KF_Spilit_Release");
    PlayerEffects_say(voice, VOICE_LINE(47));
    PlayerEffects_vibrate(voice, 11, power < 2 ? 0.7f : 1.0f);
    cameras_shake(power * 0.4f + 0.3f, power + 2.0f, game_pictureTime * (power * 10 + 30), 0.0f);
#ifdef VERSION_SCPS_15096
    cameraPunch_start(power * 0.6f, 0.0f, power * 5.0f);
#else
    cameraPunch_start(power * 0.6f, 0.0f, power * 2.0f);
#endif
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "atk_s_05");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 0, 1.0f - (power - 1) * 0.25f)->newest->tracks[0].once = 1;
    if (!player_getCharacter())
        theKnightSword->leftBehind = true;
    step = &KnightTornado::recover;
    return PlayerState_updateAll(this);
}

/* The player pulls the sword out. From frame 37 on the stick counts again, from frame 50 on anything can follow. */
inline PlayerState *KnightTornado::recover()
{
    PlayerBody *player = this->body;
    if (PlayerBody_getMotionFrame(player) >= 37.0f) {
        knight->spin.value = 0.0f;
        knight->getSpin()->reset();
        theKnightSword->leftBehind = false;
    }
    StateRequest next;
    next.flags = REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_AIM | REQUEST_JUMP | REQUEST_LIE;
    next.frame = 50.0f;
    next.blendFrames = 8;
    return playerState_createFromInput(player, next);
}

/* The turns of the model and the step forwards end, and the effect goes out. */
inline KnightSwing::~KnightSwing()
{
    PlayerBody *player = this->body;
    Mover_reset(&player->mover);
    PlayerBody_stopPush(player);
    EffectHandle_stop(&theKnightSword->effect, 1);
}

/* From the side, frames 2 to 40 of the motion. The player leans from -130 to 50 degrees. */
inline void KnightSwing::beginSwing()
{
    PlayerBody *player = this->body;
    PlayerBody_slowDown(player, 2.0f);
    PlayerBody_startPush(player, (Vector)swing.direction, easeOut, 3.0f, 0.3f);
    PlainMotionClip motion;
    PlainMotionPart part;
    MotionPart_constructBetweenFrames(&part, 1.0f, 2.0f, 40.0f);
    playerMotion_make(&motion, "atk_s_01", &part);
    MotionPlayer *__restrict__ newest = MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 0, 2.5f)->newest;
    newest->tracks[0].once = 1;
    START_TWEEN(player->mover.turn, -130.0f * DEGREE, 50.0f * DEGREE, 0.35f, easeIn);
    player->mover.turn.way = ANGLE_AS_GIVEN;
    player->mover.pivot = makeVecHighFirst(0.0f, 0.0f, -1.5f, 0.0f);
    stood = PlayerBody_getLeftLength(player) == 0.0f;
    unknown_178 = 0.0f;
    nextWanted = false;
    hitsOver = false;
    shaken = false;
    stepped = false;
    unknown_174 = 0;
}

/* Frame 14: the sound; 14 to 19 the motion is slow in the middle; 22: a step of 12 units forwards; 28: the picture shakes; 29 to
 * 36 slow once more. The stick asks for the second swing from frame 25 on; it follows at frame 32, or at 35 if the stick is
 * still held. If the stick was turned round instead, the Tornado follows. */
inline PlayerState *KnightSwing::updateSwing()
{
    PlayerBody *player = this->body;
    f32 frame = PlayerBody_getMotionFrame(player);
    if (frame > 20.0f)
        theKnightSword->growth += (1.2f - theKnightSword->growth) * 0.2f;
    f32 slowEnd = 19.0f;
    if (frame >= 14.0f && frame <= slowEnd) {
        f32 part = (frame - 14.0f) / 5.0f;
        f32 rate = 1.0f - (part - part * part) * 4.0f + 0.5f;
        playedMotion(player)->speed = rate;
    }
    if (frame > slowEnd)
        playedMotion(player)->speed = 1.0f;
    if ((s32)frame == 14)
        PlayerEffects_playSound(&player->effects, "COM3_KF_Spilit_Release");
    if (!stepped && frame >= 22.0f) {
        stepped = true;
        PlayerBody_startPush(player, (Vector)swing.direction, easeInOutEarly, 12.0f, 0.3f);
    }
    if (frame >= 21.0f && frame <= 34.0f)
        unknown_178 = fastSin((frame - 21.0f) / 13.0f * (2.0f * PI)) * 10.0f;
    else
        unknown_178 = 0.0f;
    if (frame > 28.0f && !shaken) {
        cameras_shake(1.0f, -1.5f, 0.16f, 0.0f);
        shaken = true;
    }
    if (frame >= 29.0f && frame <= 36.0f) {
        f32 part = (frame - 29.0f) / 7.0f * 0.5f;
        f32 rate = 0.8f - (part - part * part) * 4.0f * 0.65f;
        playedMotion(player)->speed = rate;
    }
    if (!hitsOver && frame >= 31.0f)
        hitsOver = true;
    if (PlayerBody_getMotionFrame(player) >= 25.0f && PlayerBody_hasInput(player, INPUT_SWING))
        nextWanted = true;
    bool follows = false;
    if ((frame >= 32.0f && nextWanted) || (frame >= 35.0f && PlayerBody_hasInput(player, INPUT_AIM)))
        follows = true;
    PlayerState *next;
    if (follows) {
        if (knight->mayTornado())
            next = KnightTornado_create(knight);
        else
            next = KnightSecondSwing_create(knight);
    } else {
        resetSpheres();
        next = 0;
    }
    return next;
}

inline KnightGirlSwing::KnightGirlSwing(KnightCostume *worn) : SwingAction(GIRL_SWING.name, worn->player), knight(worn)
{
    swing.brake = 2.0f;
    updatesToHit = 0;
    CLEAR_TWEEN(angle);
    CLEAR_TWEEN(fall);
    unknown_1AC.index = -1;
    unknown_1AC.serial = -1;
    swing.power = costumeRow()->damageStand[0];
    swing.hitFrom = 16.0f;
    swing.hitTo = 33.0f;
    swing.hitPoints = theKnightSword->spheres.spheres;
    swing.voice = VOICE_LINE(45);
    swing.sound = "COM3_HR_Dush_Jump3";
    setTrail("fx_pl_knt_magic2", 0.0f, 60.0f, 1.0f);
    swing.trailLine = &theKnightSword->trail[0].position;
    swing.noticeReach = 1;
}

/* matching device: the address of the swing is taken before the constructor of SwingAction is called, and the parameter carries it.
 * The original probably had it as an argument of its own. */
static inline PlayerBody *playerOf(KnightCostume *&costume, Swing *swing)
{
    PlayerBody *player = costume->player;
    costume = (KnightCostume *)swing;
    return player;
}

/* The sword begins to hit in frame 53 for the boy and in 48 for the girl. */
inline KnightSecondSwing::KnightSecondSwing(KnightCostume *worn) : SwingAction(SECOND_SWING.name, playerOf(worn, &swing))
{
    swing.brake = 2.0f;
    f32 from, to;
    if (player_getCharacter() == 0) {
        from = 53.0f;
        to = 60.0f;
    } else {
        from = 48.0f;
        to = 54.0f;
    }
    Swing *own = (Swing *)worn;
    own->power = costumeRow()->damageStand[1];
    own->hitFrom = from;
    own->hitTo = to;
    own->hitPoints = theKnightSword->spheres.spheres;
    own->voice = VOICE_LINE(44);
    own->sound = "COM3_HR_Dush_Jump3";
    own->trail.started = false;
    own->trail.effect = "fx_pl_knt_magic1";
    own->trail.startFrame = 40.0f;
    own->trail.duration = 99.0f;
    own->trail.width = 0.2f;
    own->cancelFrame = 70.0f;
    own->nextAction = REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_JUMP | REQUEST_LIE;
    own->trailLine = &theKnightSword->trail[0].position;
    own->noticeReach = 1;
}

inline void KnightJumpSwing::beginSwing()
{
    playMotion(body, "jp1_s_atk", 4, 1.0f);
}

/* The sword grows from frame 10 to 22. */
inline PlayerState *KnightJumpSwing::updateSwing()
{
    f32 frame = PlayerBody_getMotionFrame(body);
    if (frame >= 10.0f && frame < 22.0f)
        theKnightSword->growth += (0.9f - theKnightSword->growth) * 0.3f;
    resetSpheres();
    return 0;
}

/* With the stick pushed again a swing on the ground follows. */
inline PlayerState *KnightJumpSwing::land()
{
    if (!wantsNext())
        return 0;
    return KnightAction_createSwing(knight);
}

inline void KnightLyingSwing::beginSwing()
{
    playMotion(body, "lie_s_atk", 0, 1.0f);
}

inline PlayerState *KnightLyingSwing::updateSwing()
{
    f32 frame = PlayerBody_getMotionFrame(body);
    if (frame > 10.0f && frame < 17.0f)
        theKnightSword->growth += (0.9f - theKnightSword->growth) * 0.3f;
    resetSpheres();
    return 0;
}

inline KnightGuard::KnightGuard(KnightCostume *worn, s32 isStrong, u128 direction)
    : PlayerState(GUARD.name, worn->player), knight(worn), step(&KnightGuard::begin), hitDirection((Vector)direction),
      strong(isStrong)
{
    camera.guard = this;
    updatesLeft = (s32)(game_pictureRate * 0.6f);
}

/* scale with the result in a register of its own. */
static inline Vector scaled(Vector v, f32 factor)
{
    Vector r = __builtin_mips5900_vmulf(15, v, factor, r);
    return r;
}

/* The opposite direction. */
static inline Vector negative(Vector v)
{
    Vector zero = __builtin_mips5900_vsub(15, vf0, vf0, zero);
    zero = __builtin_mips5900_vsub(15, zero, v, v);
    return zero;
}

/* v along the ground with a length of 1. */
static inline Vector alongGround(u128 v) { return normalize((Vector)withY(v, 0.0f)); }

/* The player looks to where the hit came from. A strong hit burns and explodes; another one pushes the player back by 5 units and
 * makes a sound of metal (boy) or ice (girl). The girl's shield springs from 1.8 times its size back to 1. */
inline PlayerState *KnightGuard::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = STATE_KEEPS_LANDING | STATE_KEEPS_COSTUME;
    player->action = ACTION_PERFORM;
    PlayerFace_setMood(&player->face, 8);
    updatesToSpark = 0;
    MotionTrack *played = playedMotion(player);
    if (!playerFile_hasPart(&played->clip.name, 9, "grd") && !playerFile_hasPart(&played->clip.name, 15, "02"))
        playMotion(player, "grd_s_02", 0, 1.0f);
    u128 place = shieldPlace(knight->player);
    Vector back = scale(hitDirection, -800.0f);
    PlayerBody_lookAt(player, add((Vector)place, back));
    player->lookParts = 3;
    player->lookSpeed = 3.0f;
    player->lookHoldTime = 0.35f;
    const char *sound;
    if (strong == 1) {
        PlayerEffects_playSoundAtBody(&player->effects, "COM2_PC_Damage_Fire");
        sound = "COM2_Saru_Missile_Explosion";
    } else {
        PlayerEffects_playShieldHit(&player->effects, place, (u128)hitDirection);
        PlayerBody_startPush(player, alongGround((u128)hitDirection), easeOut, 5.0f, 0.4f);
        if (!player_getCharacter())
            sound = "COM2_NonDamage_Metal2";
        else
            sound = "COM2_PC_Damage_Ice";
    }
    PlayerEffects_playSoundAtBody(&player->effects, sound);
    if (KnightShield *shield = knight->models.shield) {
        START_TWEEN(shield->size, 1.8f, 1.0f, 1.0f, easeInOutEarly);
        void *colors = shield->model->colors;
        boss_ColorFlash_start(colors, colorFlash_getWhiteKeys(), 1.0f, 1.0f);
        shield->time = 0.0f;
    }
    PlayerBody_startHitStop(player, 0);
    step = &KnightGuard::hold;
    return PlayerState_updateAll(this);
}

/* The player turns against the hit, after a strong one faster. */
inline PlayerState *KnightGuard::hold()
{
    u128 *facing = &body->mover.facing;
    Vector back = negative(hitDirection);
    Heading_turnTo(facing, Vector_withHeight((u128)back, 0.0f), strong == 1 ? 600.0f * DEGREE : 480.0f * DEGREE);
    PlayerState *next;
    if (strong == 1) {
        next = slide();
    } else {
        PlayerBody *body = this->body;
        updateSparks();
        if (PlayerBody_isMotionOver(body))
            next = PlayerStand_create(body, 8);
        else
            next = 0;
    }
    return next;
}

/* Slides back at 90 units per second, until the time is over or the left stick is pushed. */
inline PlayerState *KnightGuard::slide()
{
    PlayerBody *player = this->body;
    updateSparks();
    PlayerState *next;
    if (--updatesLeft <= 0) {
        next = PlayerStand_create(player, 10);
    } else {
        Vector way = normalize(hitDirection);
        way = scale(way, 90.0f);
        u128 flat = withY((u128)way, 0.0f);
        HOLD_TWEEN(player->mover.velocity.flat, flat);
        f32 up = simd_getY((u128)way);
        HOLD_TWEEN(player->mover.velocity.height, up);
        EffectHandle_placement(&fire)->place.row[3] = withW(shieldPlace(knight->player), 1.0f);
        EffectHandle_placement(&sparks)->place.row[3] = withW(shieldPlace(knight->player), 1.0f);
        if (PlayerBody_hasInput(player, INPUT_MOVE)) {
            step = &KnightGuard::beginWalk;
            next = PlayerState_updateAll(this);
        } else {
            next = 0;
        }
    }
    return next;
}

inline PlayerState *KnightGuard::beginWalk()
{
    PlayerBody *player = this->body;
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "grd_s_03");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 2, 1.0f);
    step = &KnightGuard::walk;
    return PlayerState_updateAll(this);
}

/* Walks where the left stick points to. Without the stick it starts again with begin. */
inline PlayerState *KnightGuard::walk()
{
    PlayerBody *player = this->body;
    updateSparks();
    PlayerState *next;
    if (--updatesLeft <= 0) {
        next = PlayerStand_create(player, 8);
    } else if (!PlayerBody_hasInput(player, INPUT_MOVE)) {
        step = &KnightGuard::begin;
        next = PlayerState_updateAll(this);
    } else {
        Vector zero = __builtin_mips5900_vsub(15, vf0, vf0, vf0);
        u128 *facing = &this->body->mover.facing;
        Vector back = subtract(zero, hitDirection);
        Heading_turnTo(facing, Vector_withHeight((u128)back, 0.0f), strong == 1 ? 600.0f * DEGREE : 480.0f * DEGREE);
        if (PlayerBody_hasInput(player, INPUT_MOVE)) {
            PlayerBody_turnToLeft(player, 660.0f * DEGREE);
            PlayerBody_accelerate(player, 4.8f, 24.0f);
        }
        next = 0;
    }
    return next;
}

/* Fire on the shield, once or twice per second. After a strong hit the player trembles, and there are flames and a shaking
 * picture as well. */
inline void KnightGuard::updateSparks()
{
    PlayerBody *player = this->body;
    if (strong == 1)
    {
        u128 direction = (u128)hitDirection;
        f32 part = randomUpTo(2.0f);
        ((ModelParts *)player->model->chains)->offset = scaled((Vector)direction, part);
    }
    if (--updatesToSpark <= 0) {
        Vector place = (Vector)shieldPlace(knight->player);
        Vector against = negative(hitDirection);
        u128 back = (u128)against;
        {
            EffectNumber started;
            simd::Octaword name = Octaword_fromText("fx_pl_knt_FireShield");
            effects_playAlong(&started, &name, place, (Vector)makeVec(2.0f, 2.0f, 2.0f, 0.0f), back);
        }
        if (strong == 1) {
            f32 distance = PlayerBody_hasInput(player, INPUT_MOVE) ? -10.0f : 0.0f;
            f32 size = randomRange(2.3f, 3.0f);
            {
                EffectNumber started;
                simd::Octaword name = Octaword_fromText("fx_pl_knt_FireGuard1");
                Vector way = scale((Vector)back, distance);
                way = subtract(place, way);
                effects_playAlong(&started, &name, way, (Vector)makeVec(size, size, size, 0.0f),
                              back);
            }
            cameras_shake(randomRange(0.2f, 0.5f), 3.0f, 0.8f, 0.0f);
            screenGhost_start(0.8f, 0.6f);
            screenDarkness_start(0.8f, 0.3f);
            cameraPunch_start(0.8f, 0.0f, -4.0f);
        }
        updatesToSpark = (s32)(randomRange(1.0f, 2.0f) * game_pictureRate);
    }
}

/* On the ground the knight stamps; in the air the player jumps up once more, at 42 units per second. */
inline void KnightCatch::beginApproach()
{
    PlayerBody *player = this->body;
    const char *name;
    player->action = ACTION_ATTACK;
    PlayerBody_startSlide(player, -156.0f);
    s32 air = PlayerBody_isInAir(player);
    inAir = air;
    if (air) {
        name = "jp1_s_bst";
        PlayerBody_bounce(player, 42.0f);
        knight->caughtInAir = true;
        player->stateFlags &= ~STATE_NO_FALL;
    } else {
        name = "chg_s_land";
    }
    playMotion(player, name, 5, 1.0f);
    PlayerEffects_playSoundAtBody(&player->effects, "COM3_HR_Dush_Jump1");
    screenDarkness_start(1.0f, 0.4f);
    updatesToSearch = updatesOf(33.499996f);
    updatesToRing = updatesOf(17.499998f);
}

/* After 17.5 frames the ring of light appears around the player, after 33.5 frames up to 4 monkeys within 30 units are caught, in
 * all directions and up to 20 units above or below. */
inline s32 KnightCatch::updateApproach()
{
    PlayerBody *player = this->body;
    if (--updatesToRing == 0) {
        EffectNumber started;
        simd::Octaword name = Octaword_fromText("fx_pl_knt_getyou2");
        effects_playScaled(&started, &name,
                      (VectorWords)withY(player->mover.position.flat.value, player->mover.position.height.value),
                      (VectorWords)makeVec(1.0f, 1.0f, 1.0f, 0.0f));
        cameras_shake(0.3f, 3.0f, 1.0f, 0.0f);
        PlayerEffects_playSoundAtBody(&player->effects, "COM3_KF_Spilit_Release");
    }
    if (--updatesToSearch == 0) {
        if (inAir)
            PlayerBody_bounce(player, 60.0f);
        SearchCone cone;
        cone.direction = (u128)player->mover.facing;
        cone.tip = 0;
        cone.kinds = 1 << ENTITY_MONKEY;
        cone.range = 30.0f;
        cone.angle = 180.0f * DEGREE;
        cone.height = 20.0f;
        if (PlayerBody_findCatchTargets(player, cone, 4, 19))
            return APPROACH_STRIKE;
    }
    this->body->lookParts = 0;
    return APPROACH_MAY_LEAVE;
}

/* What the ring has reached is caught. */
inline s32 KnightCatch::updateStrike()
{
    body->lookParts = 0;
    return STRIKE_CAUGHT;
}

inline void KnightCatch::beginSuccess()
{
    f32 frames = game_pictureTime * 60.0f;
    scene.unknown_B4 = frames;
    scene.unknown_B8 = frames;
    scene.unknown_C0 = "fx_pl_knt_getyou1";
}

inline void KnightCatch::updateSuccess(s32 stage, f32 left)
{
    PlayerBody *player = this->body;
    player->lookParts = 0;
    setVelocity(player, 0);
}

inline void KnightCatch::beginRelease()
{
    playedMotion(body)->speed = 1.0f;
}

inline PlayerState *KnightCatch::updateRelease()
{
    StateRequest next;
    next.flags = REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_JUMP | REQUEST_LIE;
    next.frame = 74.0f;
    next.blendFrames = 10;
    return playerState_createFromInput(body, next);
}

/* The angle of a point, counted from the first axis (atan2 with the arguments the other way round). */
extern "C" {
static inline f32 knight_getAngle(f32 x, f32 y)
{
    f32 angle;
    if (x == 0.0f) {
        angle = -PI / 2.0f;
        if (!(y < 0.0f))
            angle = PI / 2.0f;
    } else {
        angle = fastAtan(y / x);
        if (x < 0.0f)
            angle += y < 0.0f ? -PI : PI;
    }
    return angle;
}
}

/* The camera looks at the player from the front. */
inline void KnightCatch::aimSuccess(FollowCamera *camera)
{
    camera->settings.distance = scene.cameraDistance;
    camera->settings.lookRate = 0.1f;
    camera->settings.lookRate2 = 0.4f;
    camera->settings.heightRate = 0.1f;
    camera->settings.heightRate2 = 0.4f;
    camera->settings.distanceRate = 0.3f;
    camera->settings.height = camera->settings.lookHeight + scene.cameraLift;
    f32 roll = scene.cameraRoll;
    PlayerBody *player = this->body;
    camera->settings.rollRate = 0.5f;
    camera->settings.roll = roll;
    WatchedTarget *subject = PlayerCameraTarget_get(player);
    Vector direction = (Vector)subject->getDirection();
    Vector zero = __builtin_mips5900_vsub(15, vf0, vf0, vf0);
    Vector back = subtract(zero, direction);
    HOLD_TWEEN(camera->yaw, wrapAngle(knight_getAngle(getZ(back), getX(back)) + scene.cameraYaw));
}

inline void KnightAction::onPutOn()
{
    knight->selectGadget(0);
    knight->setUpChains();
}

inline void KnightAction::preDraw()
{
    if (KnightShield *shield = knight->models.shield)
        ModelHolder_runPreDraw(shield);
}

/* Every frame while the knight can act. On the ground the catch in the air is allowed again. */
inline PlayerState *KnightAction::chooseAttack()
{
    PlayerBody *player = this->body;
    knight->getSpin()->update();
    updateShield();
    if (!PlayerBody_isInAir(player))
        knight->caughtInAir = false;
    return getAttack();
}

/* The button for catching comes first, then the Tornado, then the swing for what the player does. A swing does not begin again
 * while the same one runs. */
inline PlayerState *KnightAction::getAttack()
{
    PlayerState *next = 0;
    PlayerBody *player = this->body;
    PlayerState *now = inner;
    if (!(player->stateFlags & STATE_NO_GADGET)) {
        if (Costume_wantsToCatch(knight)) {
            if (!PlayerBody_isInAir(player) || (PlayerBody_isInAir(player) && !knight->caughtInAir))
                next = KnightCatch_create(knight);
        } else if (knight->mayTornado()) {
            next = KnightTornado_create(knight);
        } else if (PlayerBody_wantsStandSwing(player) && !sameNameAsWord(now->name, GIRL_SWING.name)) {
            next = KnightAction_createSwing(knight);
        } else if (PlayerBody_wantsLieSwing(player) && !sameNameAsWord(now->name, LYING_SWING.name)) {
            next = KnightLyingSwing_create(knight);
        } else if (PlayerBody_wantsJumpSwing(player) && !sameNameAsWord(now->name, JUMP_SWING.name)) {
            next = KnightJumpSwing_create(knight);
        }
    }
    return next;
}

/* The girl's shield is seen while it can block. */
inline void KnightAction::updateShield()
{
    if (knight->isGuarding())
        knight->showShield(true);
    else
        knight->hideShield(false);
    if (KnightShield *shield = knight->models.shield)
        ModelHolder_runUpdate(shield);
}

/* sameName with a comparison that the compiler makes itself. */
static inline s32 isNamed(u128 a, u128 b)
{
    s32 difference;
    asm("nor %0,$0,%1" : "=r"(difference) : "r"(equalWords(a, b)));
    return difference == 0;
}

/* The same with the comparison in assembler, too. */
static inline s32 isNamedAsm(u128 a, u128 b)
{
    s64 difference;
    s32 same;
    asm("nor %0,$0,%1" : "=r"(difference) : "r"(equalWords(a, b)));
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(difference));
    return same;
}

/* A hit that can be blocked and comes from the front costs no life. The action Guard starts, or goes on. */
inline s32 KnightAction::takeHit(Entity *source, s32 shape, const Hit *hit, s32 *answer)
{
    Name32 name = {"knight"};
    u128 effect = *DamageReceiver_getReaction(findDamageReceiver(&name.name), hit);
    if (findHitKind(hit->kind)->canBeBlocked) {
        s32 blown = isNamedAsm(effect, BLOWN.name);
        s32 same = isNamed(inner->name, GUARD.name);
        bool isStrong = blown;
        /* matching device: the first answer is in the register for the call before the second one is copied. */
        register s32 strong asm("a1") = isStrong;
        s64 guards;
        asm("" : "=r"(guards) : "0"((s64)same), "r"(strong));
        if (knight->blocks(strong, hit, same)) {
            if (!guards)
                PlayerState_changeTo(this, KnightGuard_create(knight, isStrong, (u128)hit->direction));
            *answer = REACTION_BLOCKED;
            return true;
        }
    }
    return false;
}

inline KnightModels::KnightModels()
{
    body = 0;
    shield = 0;
}

inline HitSpheres::~HitSpheres()
{
    HitSphere **list = spheres;
    s32 i = 4;
    do {
        s32 last = i - 1;
        /* matching device: the index comes first in the sum. */
        HitSphere **sphere = (HitSphere **)(last * 4 + (u32)list);
        if (*sphere) {
            delete *sphere;
            *sphere = 0;
        }
        i = last;
    } while (i != 0);
}

inline KnightSword::KnightSword(PlayerBody *owner)
    : Gadget(gadget_getModelName("knt_swd"), owner, GADGET_COSTUME), leftBehind(false), spheres(2), hiltOffset(0), tipOffset(0),
      spheresPlaced(false)
{
    theKnightSword = this;
}

inline KnightSword::~KnightSword()
{
    theKnightSword = 0;
}

inline KnightCostume::~KnightCostume() {}

inline KnightGirlSwing::~KnightGirlSwing()
{
    EffectHandle_stop(&theKnightSword->effect, 1);
    theKnightSword->spheresPlaced = false;
}

/* The player swings once, frames 2 to 35; the light starts after 8.5 frames. */
inline void KnightGirlSwing::beginSwing()
{
    PlayerBody *player = this->body;
    PlainMotionClip motion;
    PlainMotionPart part;
    MotionPart_constructBetweenFrames(&part, 1.0f, 2.0f, 35.0f);
    playerMotion_make(&motion, "atk_s_01", &part);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 4, 1.0f)->newest->tracks[0].once = 1;
    nextWanted = false;
    hitsOver = false;
    shaken = false;
    player->lookParts = 0;
    stepped = false;
    unknown_174 = 0.0f;
    stood = false;
    theKnightSword->spheresPlaced = true;
    START_TWEEN(angle, -140.0f * DEGREE, 120.0f * DEGREE, 0.4f, easeInOutEarly);
    START_TWEEN(fall, 0.0f, 1.0f, 0.35f, easeLinear);
    updatesToHit = updatesOf(8.499998f);
}

/* The light flies around the player at a distance of 25 to 17 units and a height of 3 to 16. What is between the player's chest
 * and the light is hit, 10 units to each side. The stick asks for the second swing from frame 32 on; it follows when the
 * motion and the way of the light are over. */
inline PlayerState *KnightGirlSwing::updateSwing()
{
    PlayerBody *player = this->body;
    if (PlayerBody_getMotionFrame(player) > 32.0f && PlayerBody_hasInput(player, INPUT_SWING))
        nextWanted = true;
    bool over = false;
    if (PlayerBody_isMotionOver(player) && Tween_getPart(&angle, angle.time) >= 1.0f)
        over = true;
    if (over) {
        if (knight->mayTornado())
            return KnightTornado_create(knight);
        if (nextWanted)
            return KnightSecondSwing_create(knight);
        if (PlayerBody_hasInput(player, INPUT_AIM))
            return KnightSecondSwing_create(knight);
        return PlayerStand_create(player, 12);
    }
    if (--updatesToHit == 0) {
        theKnightSword->startEffect(1.25f);
        screenGhost_start(0.2f, 0.4f);
        screenDarkness_start(0.3f, 0.2f);
        cameras_shake(0.2f, 3.0f, 0.8f, 0.0f);
    }
    Tween *fallTrack = &fall;
    Tween *angleTrack = &angle;
    f32 height = fall.value * 13.0f + 3.0f;
    f32 distance = fall.value * -8.0f + 25.0f;
    Matrix place = product(*PlayerBody_getModelMatrix(player), rotationY(angle.value));
    lightPlace = multiplyMatrixVector(&place, (u128)makeVec(0.0f, height, distance, 1.0f));
    if (updatesToHit <= 0) {
        Tween_update(angleTrack);
        Tween_update(fallTrack);
        KnightSword *sword = theKnightSword;
        sword->hitRadius = 6.0f;
        sword->tipOffset = sword->hiltOffset = 0;
        sword->spheres.spheres[0]->center = jointPlace(player, 3);
        sword->spheres.spheres[0]->radius = 10.0f;
        sword->spheres.spheres[1]->center = lightPlace;
        sword->spheres.spheres[1]->radius = 10.0f;
        sword->spheresPlaced = true;
    }
    return 0;
}

inline KnightSecondSwing::~KnightSecondSwing()
{
    Mover_reset(&body->mover);
}

/* The same motion from frame 40 on. The player leans from 60 to -40 degrees. */
inline void KnightSecondSwing::beginSwing()
{
    PlayerBody *player = this->body;
    unknown_169 = false;
    shaken = false;
    stepped = false;
    START_TWEEN(player->mover.turn, 60.0f * DEGREE, -40.0f * DEGREE, 0.4f, easeIn);
    player->mover.turn.way = ANGLE_AS_GIVEN;
    Heading_turnTo(&player->mover.facing, (u128)((Vector)swing.direction), 600.0f * DEGREE);
    PlainMotionClip motion;
    PlainMotionPart part;
    MotionPart_constructFromFrame(&part, 1.0f, 40.0f);
    playerMotion_make(&motion, "atk_s_01", &part);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 2, 1.0f)->newest->tracks[0].once = 1;
}

/* Frame 53: a step of 10 units forwards; 57: the picture shakes. */
inline PlayerState *KnightSecondSwing::updateSwing()
{
    PlayerBody *player = this->body;
    f32 frame = PlayerBody_getMotionFrame(player);
    if (!stepped && frame >= 53.0f) {
        PlayerBody_startPush(player, (Vector)swing.direction, easeOut, 10.0f, 0.4f);
        stepped = true;
    }
    if (frame >= 48.0f && frame <= 62.0f)
        unknown_16C = fastSin((frame - 48.0f) / 14.0f * (2.0f * PI)) * 6.0f;
    else
        unknown_16C = 0.0f;
    if (frame > 57.0f && !shaken) {
        cameras_shake(0.7f, -1.0f, 0.25f, 0.0f);
        shaken = true;
    }
    resetSpheres();
    return 0;
}

inline KnightGuard::~KnightGuard()
{
    EffectNumber *first = &fire;
    if (EffectHandle_isAlive(first))
        EffectHandle_remove(first);
    EffectNumber *second = &sparks;
    if (EffectHandle_isAlive(second))
        EffectHandle_remove(second);
    PlayerBody_stopPush(body);
    screen_doNothingWithNumber(1.0f);
    screen_setShare(128);
}

inline KnightModels::~KnightModels()
{
    ModelHolder **list = &body;
    s32 i = 2;
    do {
        s32 last = i - 1;
        /* matching device: the index comes first in the sum. */
        ModelHolder **model = (ModelHolder **)(last * 4 + (u32)list);
        if (*model) {
            delete *model;
            *model = 0;
        }
        i = last;
    } while (i != 0);
}

#endif
