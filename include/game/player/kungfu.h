#ifndef GAME_PLAYER_KUNGFU_H
#define GAME_PLAYER_KUNGFU_H

/*
 * The kung-fu costume ("kfu"): the player fights with hands and feet, and holds two bowls that turn into a net for a catch.
 *
 * What the fighter can do, and the class for it (the names in brackets are the original names of the actions):
 *
 *   right stick on the ground  KungfuCombo ("Combo"): up to five blows, each one asked for with a push of the stick
 *   right stick, lying         the same with one kick only
 *   right stick in the air     KungfuJumpKick ("JumpKick"): flies to an enemy
 *   right stick turned round   KungfuPowerCharge ("PowerCharge"): for ten seconds every hit takes 1.37 times as much
 *   the button for catching    KungfuCatch: up to four monkeys around the player
 *   during a blow or a kick    shots that come from the front are thrown off (KungfuAction::takeHit)
 *
 * How much a hit takes comes from the fighter's row in costumeconfig.exdb. In the combo it is not the blow that counts but how
 * many hits have landed before: damage_std1 for the first one, then damage_sp1, damage_sp2, damage_sp3, and damage_sp4 for all
 * others. The kick in the air has damage_jp1.
 *
 * All frames are frames of the player's motion, 60 per second.
 */

/* matching device: the original calls this destructor here (gadget.h). */
#define HIT_SPHERES_ATTRIBUTE __attribute__((noinline))
#include "game/gadgets/net.h"
#include "game/gadgets/slingshot.h"
#include "game/player/chains.h"
#include "game/player/costume_base.h"
#include "game/player/matrix.h"
#include "game/player/stick_counter.h"
#include "game/player/travel_actions.h"
#include "random_range.h"
#include "voice_line.h"

struct KungfuCostume;

extern "C" const f32 kungfuTurnLevels[2];  /* 1.0, 2.0: the levels of the counter for turns of the stick */

/* What strikes. */
enum KungfuLimb {
    LIMB_LEFT_HAND = 0,
    LIMB_RIGHT_HAND = 1,
    LIMB_LEFT_FOOT = 2,
    LIMB_RIGHT_FOOT = 3,            /* also during the JumpKick */
    LIMB_LYING = 4,                 /* the kick while lying: the right foot of the boy, the left one of the girl */
    LIMB_NONE = -1
};

/* One blow of the combo. */
struct KungfuMove {
    const char *motion;             /* "atk_w_01" */
    s32 blendFrames;
    s32 next;                       /* the blow after this one, -1: none */
    f32 searchDegrees;              /* an enemy is looked for so far to each side */
    f32 step, stepSeconds;          /* the player moves forwards by this */
    KungfuLimb limb;
    f32 hitFrom, hitTo;             /* frames */
    f32 radius;                     /* of the hits */
    s32 voice;                      /* line for PlayerEffects_say */
    const char *hitSounds[2];       /* when it hits; 0: none */
    const char *sound;
};                                  /* 0x38 */

enum {
    MOVE_FIRST = 0,
    MOVE_LAST = 4,                  /* the fifth one; against a monster in a machine it comes at once (ENTITY_GIMMICK) */
    MOVE_LYING = 6
};

/* The two bowls, or the net in their place. */
struct KungfuWeapon : Gadget {
    GadgetModel leftBowl;                 /* 0x80; the one in the right hand is the model of the gadget */
    GadgetModel net;                      /* 0xB4 */
    Matrix netEnd;                  /* 0xF0: where a caught monkey hangs */
    bool netShown;                  /* 0x130 */
    bool netMoved;                  /* 0x131: attach has to calculate netEnd again */
    bool caught;                    /* 0x132: a monkey is in the net: the net is larger and moves slowly */
    bool netStops;                  /* 0x133: netEnd stays as it is */
    s32 updatesToMove;              /* 0x134: of a net with a monkey: counts down */

    inline KungfuWeapon(PlayerBody *owner);
    inline virtual ~KungfuWeapon();
    virtual void onSelect() {}
    virtual void attach();
    inline virtual void onUpdate();
    inline virtual void setModelVisible(bool visible);

    void showNet(u8 on, u8 powered);
};                                  /* 0x140 */

struct KungfuCostume : Costume {
    ModelList body;                 /* 0x30 */
    StickCounter spin;              /* 0x40: how often the right stick has turned; four times ask for PowerCharge */
    HitSpheres spheres;             /* 0x80: two: a blow hits what is between them */
    AimList targets;                /* 0x90 */
    s32 unknown_A0;
    s32 powerUpdates;               /* 0xA4: above 0: the player has the power of PowerCharge for so long */
    KungfuLimb limb;                /* 0xA8: what strikes now */
    const char *hitSounds[2];       /* 0xAC */
    s32 hits;                       /* 0xB4: how many hits of this combo have landed */
    f32 powers[5];                  /* 0xB8: what the first hit takes, the second one, ... */

    inline KungfuCostume(PlayerBody *owner);
    inline virtual ~KungfuCostume();

    void setUpChains();
    s32 getJoint(s32 which);
    void startEffect();
    void addHit(s64 serial, f32 from, f32 to, f32 power);

    /* Sets `spin` up and returns the number of spheres.
     * matching device: the original does this after the constructor of `body` and before the one of `spheres`. */
    u32 startSpin()
    {
        spin.value = 0.0f;
        spin.levels = 2;
        spin.levelStart = kungfuTurnLevels;
        spin.quietTime = 0.0f;
        spin.pushes = 0;
        spin.sincePush = 0.0f;
        spin.longestPause = game_pictureTime * 20.0f;
        spin.mode = 0;
        spin.methods = &StickCounter_table;
        spin.direction = 0;
        return 2;
    }
    bool hasPower() const { return powerUpdates > 0; }
    /* The right stick has made a whole turn on the ground. */
    bool mayCharge() const { return spin.pushes >= 4 && !PlayerBody_isInAir(player); }
    void setHitSounds(const char *first, const char *second)
    {
        hitSounds[0] = first;
        hitSounds[1] = second;
    }
};                                  /* 0xD0 */

struct KungfuAction : CostumeAction {
    KungfuCostume *kungfu;          /* 0x38: the same as costume */

    KungfuAction(PlayerBody *owner, KungfuCostume *worn) : CostumeAction(owner, worn), kungfu((KungfuCostume *)costume) {}
    inline virtual ~KungfuAction();
    inline virtual void onPutOn();
    inline virtual PlayerState *chooseAttack();
    inline virtual s32 takeHit(Entity *source, s32 shape, const Hit *hit, s32 *answer);

    inline PlayerState *getAttack() NOT_INLINED;
    inline void updatePower() NOT_INLINED;
};                                  /* 0x40 */

/* A hit of the hands or feet. */
struct KungfuHit : GadgetHit {
    KungfuCostume *kungfu;          /* 0x60 */

    KungfuHit(PlayerBody *player, s64 serial, f32 power, const FrameRange *range, HitSphere *start, HitSphere *end)
        : GadgetHit(player, serial, power, range, start, end)
    {
    }
    inline virtual s32 hit(Entity *target, s32 shape);
};                                  /* 0x70 */

struct KungfuCombo : PlayerState {
    KungfuCostume *kungfu;          /* 0x2C */
    PlayerState *(KungfuCombo::*step)(); /* 0x30: begin, then strike */
    u128 direction;                 /* 0x40: of the blow */
    s32 move;                       /* 0x50: index in kungfuMoves, -1: none yet */
    f32 time;                       /* 0x54: seconds since the blow began */
    bool lying;                     /* 0x58 */
    bool nextWanted;                /* 0x59: the stick was pushed again */
    s64 serial;                     /* 0x60: number of the hits of this blow */

    inline KungfuCombo(KungfuCostume *worn);
    inline virtual ~KungfuCombo() {}
    inline virtual void preDraw();
    virtual PlayerState *update() { return (this->*step)(); }

    inline PlayerState *begin();
    inline PlayerState *strike();
    inline PlayerState *startMove(s32 index) NOT_INLINED;
};                                  /* 0x70 */

struct KungfuJumpKick : PlayerState {
    KungfuCostume *kungfu;          /* 0x2C */
    PlayerState *(KungfuJumpKick::*step)(); /* 0x30: begin, then fly */
    Vector direction;               /* 0x40 */
    s64 serial;                     /* 0x50 */
    Tween rise;                     /* 0x58: the way up or down to the target, as a speed */
    s32 updatesToFly;               /* 0x70: counts down */

    inline KungfuJumpKick(KungfuCostume *worn);
    inline virtual ~KungfuJumpKick();
    inline virtual void preDraw();
    virtual PlayerState *update() { return (this->*step)(); }

    inline PlayerState *begin();
    inline PlayerState *fly();
};                                  /* 0x80 */

struct KungfuPowerCharge : PlayerState {
    KungfuCostume *kungfu;          /* 0x2C */
    PlayerState *(KungfuPowerCharge::*step)(); /* 0x30: begin, then charge */
    u8 unknown_38[0x18];
    EffectHandle effect;            /* 0x50: ends with this action, but nothing here starts it */
    s32 unknown_54;
    s32 updatesToPower;             /* 0x58: counts down; at 0 the player gets the power */
    s32 unknown_5C;                 /* 0x5C: 0.3 to 0.45 seconds as updates; nothing here reads it */
    s32 unknown_60;
    bool unknown_64;
    s32 updatesToEnd;               /* 0x68 */

    inline KungfuPowerCharge(KungfuCostume *worn) NOT_INLINED;
    inline virtual ~KungfuPowerCharge();
    virtual PlayerState *update() { return (this->*step)(); }

    inline PlayerState *begin();
    inline PlayerState *charge();
};                                  /* 0x70 */

struct KungfuCatch : CatchAction {
    KungfuCostume *kungfu;          /* 0x194 */
    bool unknown_198;               /* 0x198: true until something is caught */
    bool inAir;                     /* 0x199: the catch began in the air, and the player has not come down yet */
    s32 updatesToSearch;            /* 0x19C: counts down; at 0 the monkeys are looked for */
    s32 updatesToSound;             /* 0x1A0 */
    s32 updatesToStop;              /* 0x1A4: in the release: counts down; at 0 the net stays where it is */

    inline KungfuCatch(KungfuCostume *worn);
    inline virtual ~KungfuCatch();
    inline virtual void beginApproach();
    inline virtual s32 updateApproach();
    virtual void beginStrike();
    inline virtual s32 updateStrike();
    inline virtual void beginSuccess();
    inline virtual void updateSuccess(s32 stage, f32 left);
    inline virtual void aimSuccess(FollowCamera *camera);
    inline virtual void beginRelease();
    inline virtual PlayerState *updateRelease();
    virtual void aimRelease(FollowCamera *camera) {}
    virtual void beginFailure() {}
    virtual PlayerState *updateFailure() { return 0; }

    inline void land();
};                                  /* 0x1B0 */

/* What a hit does to the player: the answer of takeHit. */
enum HitReaction {
    REACTION_BLOCKED = 3
};

/* More of PlayerAction. */
static const PlayerAction ACTION_CHARGE = (PlayerAction)40;     /* PowerCharge */

/* A part of an enemy that flies away when it is destroyed. */
struct Debris;

/* Red, green, blue and how strong, 0 to 1. */
struct Color {
    u128 lanes;

    Color() {}
#ifdef VERSION_SCPS_15096
    explicit Color(s32) { lanes = 0; }
#endif
    Color(f32 red, f32 green, f32 blue, f32 strength) { lanes = makeVec(red, green, blue, strength); }
};

/* One step of a series of colors for the model. */
struct ColorStep {
    Color color;
    s32 updates;                    /* how long; -1: this is the last one */

};

/* The running series of colors of a model (PlayerModel::colors). */
struct ColorPlayer {
    u8 unknown_00[0x24];
    s32 unknown_24;
};

/* The same functions as in the player's own headers, with other types of the arguments. */
void ModelNode_update(GadgetModel *) asm("ModelNode_update");                /* its update */

extern "C" {
extern KungfuWeapon *theKungfuWeapon;       /* the weapon, or 0 */
extern const KungfuMove kungfuMoves[7];
#ifdef VERSION_SCPS_15096
extern ColorStep kungfuPowerColors[8];      /* the player glows red while the power comes */
extern ColorStep D_JP_0071E920[4];          /* the same while the player has the power */
#else
extern ColorStep kungfuPowerColors[6];      /* the player glows red while the power comes */
#endif
extern PlayerEntity *currentPlayer;
extern s64 D_006A2F28;                      /* number of the next hit */

PlayerState *KungfuCombo_create(KungfuCostume *kungfu);
PlayerState *KungfuJumpKick_create(KungfuCostume *kungfu);
PlayerState *KungfuPowerCharge_create(KungfuCostume *kungfu);
PlayerState *KungfuCatch_create(KungfuCostume *kungfu);
void kungfuPowerColors_construct(s32 init, s32 priority);
void kungfuPowerColors_constructAtStart();

/* The player */
s32 isPlayer(Entity *);
void PlayerBody_turnToRight(PlayerBody *, f32 speed);   /* turns to where the right stick points to; radians per second */
void PlayerBody_warnMonkeys(PlayerBody *, s32 reach, u128 direction);   /* the monkeys in reach notice the attack */
void PlayerBody_bounce(PlayerBody *, f32 rise);         /* throws the player up, and forwards at 12 units per second */
void PlayerEffects_playShieldHit(PlayerEffects *, u128 point, u128 direction);    /* sparks and sound of a hit that was thrown off */
void PlayerEffects_playAtJoint(PlayerEffects *, EffectNumber *result, s32 joint, const char *effect, f32 size); /* an effect at a joint */
/* Hits */
/* The point, moved towards the center until it is at most so far away from it. */
Vector GadgetHit_limitDistance(GadgetHit *, Vector point, Vector center, f32 distance);
void Debris_launch(Debris *, Vector direction, Vector point, f32 seconds, f32 strength);    /* the part flies away */
void effect_followPosition(Debris *, EffectNumber *, f32 seconds);  /* ties an effect to it */
/* The model */
void boss_ColorFlash_start(void *colors, const ColorStep *steps, f32 speed, f32 strength);
void boss_ColorFlash_stop(void *colors);           /* ends the colors */
void gadget_playPopSound(GadgetModel *);                /* a flash of light on the model */
/* The picture */
void screenDarkness_start(f32 seconds, f32 strength);
void cameraPunch_start(f32, f32, f32);
}

/* matching device: these texts have names of their own because the original has them in front of the numbers of the functions.
 * kungfu.cpp defines them. */
extern const char BOWLS_MODEL[], NET_MODEL[], KICK_HIT_SOUND[];

#define KICK_SOUND "COM3_KF_Swing6_L"

/* The original names of the actions. */
#define COMBO NAME16("Combo")
#define JUMP_KICK NAME16("JumpKick")

/* The rest of this file is the functions that the original had inside the classes. */

/* The place of a joint of the player's model. */
static inline const u128 &jointPlace(const PlayerBody *player, s32 joint) { return player->joints[joint].position; }

/* A motion of the player from its first to its last frame. */
static inline void playMotion(PlayerBody *player, const char *name, s32 blendFrames, f32 rate)
{
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, name);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, blendFrames, rate)->newest->tracks[0].once = 1;
}

/* The same from a frame on. matching device: the name and blendFrames are references, so that they are read where they are
 * used. */
static inline void playMotionFrom(PlayerBody *player, const char *const &name, f32 rate, f32 frame, const s32 &blendFrames)
{
    PlainMotionClip motion;
    PlainMotionPart part;
    MotionPart_constructFromFrame(&part, rate, frame);
    playerMotion_make(&motion, name, &part);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, blendFrames, 1.0f)->newest->tracks[0].once = 1;
}

inline KungfuWeapon::~KungfuWeapon()
{
    theKungfuWeapon = 0;
}

/* The bones that swing by themselves move on. */
static inline void moveFollowers(const GadgetModel &model)
{
    Animator *animator = model.object->animator;
    if (animator->followers)
        Animator_updateSimulations(animator);
}

/* A net with a monkey in it moves only every 2.5 frames. */
inline void KungfuWeapon::onUpdate()
{
    if (netShown) {
        if (!caught || --updatesToMove == 0) {
            updatesToMove = updatesOf(2.4999988f);
            moveFollowers(net);
            netMoved = true;
        }
        ModelNode_update(&net);
    } else {
        moveFollowers(*model);
        moveFollowers(leftBowl);
        ModelNode_update(&leftBowl);
    }
}

inline void KungfuWeapon::setModelVisible(bool visible)
{
    bool bowls = visible && !netShown;
    bool net = visible && netShown;
    ModelNode_setShown(model, bowls);
    ModelNode_setShown(&leftBowl, bowls);
    ModelNode_setShown(&this->net, net);
}

inline KungfuCostume::KungfuCostume(PlayerBody *owner)
    : Costume(owner, 1), spheres(startSpin()), targets(5), powerUpdates(0), limb(LIMB_NONE), hits(0)
{
    simd::Octaword name;
    playerFile_makePlayer(&name, COSTUME_KUNGFU, 0);
    simd::Octaword file = name;
    body.models[0] = loadModel(&file);
    PlayerBody_setHold(owner, 1);
    setUpChains();
    gadgets.items[0] = new KungfuWeapon(owner);
    hitSounds[1] = 0;
    hitSounds[0] = 0;
    const ExdbCostumeConfig *row = costumeRow();
    powers[0] = row->damageStand[0];
    powers[1] = row->damageSpecial[0];
    powers[2] = row->damageSpecial[1];
    powers[3] = row->damageSpecial[2];
    powers[4] = row->damageSpecial[3];
}

/* No place: the effect gets one later. */
static inline Vector nowhere()
{
    Vector zero;
    /* matching device: the compiler cannot make a vector of floats from the number 0. */
    asm("" : "=r"(zero) : "0"((u128)0));
    return zero;
}

/* The direction of a vector. */
static inline Vector towards(Vector v)
{
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, dotVec(v, v), 1));
    return scale(v, inverse);
}

/* matching device: effects_playAlong with the place and the size as integers and the direction as a vector. That gives the right
 * order of the arguments. */
typedef EffectNumber *(*EffectStarter)(EffectNumber *result, const simd::Octaword *effect, u128 position, u128 size,
                                       Vector direction);

/* Hits one target. With the power of PowerCharge the hit takes 1.37 times as much, and the parts of a destroyed enemy burn. The
 * picture stands still for 3 frames, 7 in the air and 11 after a large blow (radius 9 or more), and the player is pushed back a
 * little. Only an answer of 1 counts for the combo. */
inline s32 KungfuHit::hit(Entity *target, s32 shape)
{
    if (isPlayer(target))
        return 0;
    Hit message;
    EffectNumber started;
    Vector up = (Vector)makeVec(0.0f, 8.0f, 0.0f, 0.0f);
    Vector place = add(target->position, up);
    Vector from = (Vector)start->center;
    Vector limb = (Vector)end->center;
    Vector point = GadgetHit_limitDistance(this, add(scale(limb, 0.3f), scale(place, 0.7f)), from, 8.0f);
    /* matching device: the difference stays in vf3 until its height is taken out. */
    register Vector way asm("vf3") = subtract(place, from);
    asm("" : "+j"(way));
    Vector direction = towards((Vector)withY((u128)way, 0.0f));
    f32 power = this->power;
    if (kungfu->hasPower())
        power = wholePart(power * 1.3724999f);
    s128 kind = player->lying ? NAME16("low") : 0;
    Entity *hitter = (Entity *)currentPlayer;
    s64 number = serial;
    /* matching device: stored as integers, in this order. */
    (u128 &)message.direction = (u128)direction;
    (u128 &)message.position = (u128)point;
    message.power = power;
    message.kind = kind;
    message.serial = number;
    s32 answer = target->onHit(hitter, shape, &message);
    if (!answer)
        return 0;
    if ((answer ^ 1) == 0) /* matching device: the same as answer == 1 */
        kungfu->hits++;
    /* matching device: the costume in t5, and the comparison cut to a byte. */
    register KungfuCostume *worn asm("t5") = kungfu;
    PlayerBody *player = worn->player;
    s32 powered = worn->powerUpdates > 0;
    powered = (u8)powered;
    Debris **parts = (Debris **)target->query(NAME16("finishblow"));
    if (parts) {
        for (s32 i = 0; i < 2; ++i) {
            Debris *part = parts[i];
            if (!part)
                continue;
            f32 seconds = randomRange(0.06f, 0.1f);
            Debris_launch(part, direction, point, seconds, this->power * 0.099999994f);
            if (powered) {
                simd::Octaword name = Octaword_fromText("fx_pl_kfu_powatk2");
                ((EffectStarter)effects_playAlong)(&started, &name, 0, makeVec(0.7f, 0.7f, 0.7f, 0.0f), direction);
                effect_followPosition(part, &started, 0.0f);
            }
        }
    }
    f32 radius = start->radius;
    f32 size = lesser(radius * 0.16666666f, 1.5f);
    const char *effect;
    f32 back;
    s32 frames;
    if (radius >= 9.0f) {
        size = 1.5f;
        back = -3.0f;
        effect = "fx_pl_kfu_hit1";
        frames = 11;
        effects_playFocusLines();
        screenGhost_start(0.3f, 0.4f);
        cameraPunch_start(0.2f, 3.0f, -5.0f);
    } else {
        back = -1.5f;
        effect = "fx_pl_kfu_hit1";
        frames = 3;
        if (PlayerBody_isInAir(player)) {
            back = -2.0f;
            frames = 7;
            size = 1.25f;
            u128 slower = makeVec(0.25f, 0.3f, 0.25f, 0.0f);
            VectorTween_scale(&player->mover.velocity.flat, withY(slower, 0.0f));
            f32 up = player->mover.velocity.height.value * simd_getY(slower);
            HOLD_TWEEN(player->mover.velocity.height, up);
        }
    }
    if (powered) {
        size = 0.5f;
        effect = "fx_pl_kfu_powcharge";
    }
    {
        Vector extent = (Vector)makeVec(size, size, size, 0.0f);
        simd::Octaword name = Octaword_fromText(effect);
        /* matching device: the address of the name is copied between the other arguments, with the place in fp. */
        EffectNumber *out = &started;
        simd::Octaword *text;
        register Vector where asm("fp") = point;
        asm("move %0,%3" : "=r"(text), "+r"(where), "+r"(extent) : "r"(&name), "r"(out));
        ((EffectStarter)effects_playAlong)(out, text, (u128)where, (u128)extent, direction);
    }
    PlayerBody_startHitStop(player, frames);
    if (kungfu->hasPower())
        back *= 1.5f;
    PlayerBody_startPush(player, direction, easeOut, back, 0.2f);
    for (s32 i = 0; i < 2; ++i) {
        const char *sound = kungfu->hitSounds[i];
        if (i == 0 && powered)
            sound = "COM2_Saru_Missile_Shoot";
        if (sound)
            PlayerEffects_playSoundAtBody(&player->effects, sound);
    }
    cameras_shake(0.1f, 2.0f, 0.3f, 0.0f);
    return 1;
}

/* A blow hits what is between the player's chest and the hand or foot. */
inline void KungfuCombo::preDraw()
{
    PlayerBody *player = this->body;
    s32 index = move;
    if (index != -1) {
        HitSphere *chest = kungfu->spheres.spheres[0];
        chest->center = jointPlace(player, JOINT_CHEST);
        const KungfuMove *now = &kungfuMoves[index];
        chest->radius = now->radius;
        u128 place = jointPlace(player, kungfu->getJoint(now->limb));
        kungfu->spheres.spheres[1]->center = place;
    }
}

inline PlayerState *KungfuCombo::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = STATE_KEEPS_LANDING | STATE_STAYS_ON_GROUND | STATE_NO_GADGET;
    direction = PlayerBody_getRightDirection(player);
    player->lying = lying;
    startMove(lying ? MOVE_LYING : MOVE_FIRST);
    player->action = ACTION_PERFORM;
    PlayerBody_startSlide(player, -234.0f);
    kungfu->hits = 0;
    step = &KungfuCombo::strike;
    return PlayerState_updateAll(this);
}

static inline s32 atMost(s32 value, s32 most)
{
    /* matching device: the minimum of packed words, one instruction. */
    s128 packed;
    __asm__("pminw %0,%1,%2" : "=r"(packed) : "r"(value), "r"(most));
    __asm__("sll %0,%1,0" : "=r"(value) : "r"(packed));
    return value;
}

/* From 0.1 seconds on the stick turns the player and asks for the next blow; the motion then runs 2.5 times as fast (3 times with
 * the power) to its end, where the next blow begins. After 0.4 seconds a stick that was turned round begins PowerCharge
 * instead. What a hit takes depends on how many hits of this combo have landed. */
inline PlayerState *KungfuCombo::strike()
{
    PlayerBody *player = this->body;
    const KungfuMove *now = &kungfuMoves[move];
    bool powered = kungfu->hasPower();
    time += game_pictureTime;
    if (time > 0.4f && !powered) {
        if (kungfu->mayCharge())
            return KungfuPowerCharge_create(kungfu);
    }
    if (time > 0.1f) {
        if (PlayerBody_getRightLength(player) > 0.9f) {
            player->pushDirection = PlayerBody_getRightDirection(player);
            PlayerBody_turnToRight(player, 600.0f * DEGREE);
        }
        if (PlayerBody_hasInput(player, INPUT_SWING)) {
            nextWanted = true;
            direction = PlayerBody_getRightDirection(player);
            if (now->next != -1) {
                f32 speed = powered ? 3.0f : 2.5f;
                playedMotion(player)->speed = speed;
            }
        }
    }
    if (PlayerBody_isMotionOver(player)) {
        if (nextWanted && now->next != -1)
            return startMove(now->next);
        StateRequest next;
        next.flags = REQUEST_REST | REQUEST_LIE_AGAIN;
        next.frame = -1.0f;
        next.blendFrames = 8;
        return playerState_createFromInput(player, next);
    }
    KungfuCostume *worn = kungfu;
    f32 to = now->hitTo;
    f32 power = worn->powers[atMost(worn->hits, 4)];
    f32 from = now->hitFrom;
    worn->addHit(serial, from, to + 0.1f, power);
    return 0;
}

/* Begins a blow. It goes to the best enemy within 40 units, or else to where the stick points. An enemy that is a part of the stage
 * (ENTITY_GIMMICK) gets the last blow at once. With the power the step is 1.5 times as long; it is half as long if the player looks
 * away from the enemy. */
inline PlayerState *KungfuCombo::startMove(s32 index)
{
    PlayerBody *player = this->body;
    if (index == -1)
        return PlayerStand_create(player, 8);
    move = index;
    const KungfuMove *now = &kungfuMoves[index];
    AimList *targets = &kungfu->targets;
    f32 zero = 0.0f;
    u128 place = placeOf(player);
    SearchCone cone;
    /* matching device: stored as a SearchKind, so that the compiler may move it. */
    (SearchKind &)cone.kinds = SEARCH_SHOOTABLE;
    cone.angle = now->searchDegrees * DEGREE;
    cone.height = 0.0f;
    cone.direction = direction;
    cone.range = 40.0f;
    cone.tip = place;
    AimList_findTargets(targets, &cone, 1, 1);
    Target *target = AimList_choose(targets, 0);
    if (target) {
        Vector way = subtract((Vector)target->position, (Vector)place);
        way = normalize((Vector)withY((u128)way, zero));
        direction = (u128)way;
#ifndef VERSION_SCPS_15096
        if (AimTarget_getEntity(target))
#endif
        if (AimTarget_getEntity(target)->kind == ENTITY_GIMMICK) {
            move = MOVE_LAST;
            now = &kungfuMoves[MOVE_LAST];
        }
    }
    serial = newSerial();
    kungfu->limb = now->limb;
    Heading_turnTo(&player->mover.facing, direction, 1200.0f * DEGREE);
    f32 distance = now->step;
    TweenCurve curve;
    if (kungfu->hasPower()) {
        distance *= 1.5f;
        curve = easeOut;
    } else {
        curve = easeInOutEarly;
    }
    Vector ahead = (Vector)direction;
    if (getX(dotVec((Vector)player->mover.facing, ahead)) < -0.2f)
        distance *= 0.5f;
    PlayerBody_startPush(player, ahead, curve, distance, now->stepSeconds);
    PlayerBody_warnMonkeys(player, 1, direction);
    playMotionFrom(player, kungfuMoves[move].motion, 1.0f, 2.0f, now->blendFrames);
    kungfu->startEffect();
    PlayerEffects_say(&player->effects, now->voice);
    PlayerEffects_playSoundAtBody(&player->effects, now->sound);
    kungfu->setHitSounds(now->hitSounds[0], now->hitSounds[1]);
    time = 0.0f;
    nextWanted = false;
    return 0;
}

inline KungfuJumpKick::~KungfuJumpKick()
{
    Mover_reset(&body->mover);
}

/* The kick hits what is between the player's waist and a point 6 units in front, within 7 units. The player is turned around a point
 * 10 units above the ground. */
inline void KungfuJumpKick::preDraw()
{
    PlayerBody *player = this->body;
    HitSphere *waist = kungfu->spheres.spheres[0];
    waist->center = jointPlace(player, JOINT_WAIST);
    waist->radius = 7.0f;
    HitSphere *front = kungfu->spheres.spheres[1];
    Vector ahead = scale((Vector)player->mover.facing, 6.0f);
    Vector point = add((Vector)placeOf(player), ahead);
    point = add(point, (Vector)makeVec(0.0f, 8.0f, 0.0f, 0.0f));
    front->center = (u128)point;
    player->mover.pivot = makeVec(0.0f, 10.0f, 0.0f, 0.0f);
}

/* For 0.1 seconds the player goes back at 60 units per second and up at 30. */
inline PlayerState *KungfuJumpKick::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = STATE_NO_KEEP_OFF | STATE_NO_LEDGE | STATE_NO_FALL | STATE_NO_GADGET | STATE_KEEPS_COSTUME;
    player->action = ACTION_PERFORM;
    PlayerBody_startSlide(player, -234.0f);
    updatesToFly = (s32)(game_pictureRate * 0.1f);
    playMotion(player, "jp1_w_atk", 0, 1.0f);
    direction = (Vector)PlayerBody_getRightDirection(player);
    PlayerBody_turnToRight(player, 300.0f * DEGREE);
    Vector back = scale(direction, -60.0f);
    setVelocity(player, withY((u128)back, 30.0f));
    kungfu->limb = LIMB_RIGHT_FOOT;
    step = &KungfuJumpKick::fly;
    PlayerState *next = PlayerState_updateAll(this);
    /* matching device: the original has the texts of kungfuMoves here, in front of the numbers of the functions below. This is
     * the one of them that KungfuJumpKick::fly uses too. */
    asm("# %1" : "+r"(next) : "i"(KICK_SOUND));
    return next;
}

/* The last push of the player is over. */
static inline bool pushIsOver(const PlayerBody *player) { return player->push.duration <= player->push.time; }

/* Splits a way into its direction and its length. */
static inline void splitWay(Vector way, Vector &direction, f32 &distance)
{
    /* matching device: the way stays in vf3 and its square in vf2, which both results use. */
    register Vector delta asm("vf3") = way;
    asm("" : "+j"(delta));
    register Vector square asm("vf2") = dotVec(delta, delta);
    f32 q = __builtin_mips5900_vrsqrt(vf0, 8, square, 1);
    distance = __builtin_sqrtf(getX(square));
    direction = scale(delta, __builtin_mips5900_vwaitq(q));
}

/* Then the player flies in 0.25 seconds to the best enemy within 35 units (50 with the power) and 60 degrees, or without one
 * forwards and 15 units down. It hits from frame 14 to 23. When the way is over the player goes on at 150 units per second and
 * can fall. */
inline PlayerState *KungfuJumpKick::fly()
{
    /* matching device: a 128-bit use of s0 gives that register a 16-byte place on the stack. */
    register s128 wide asm("s0");
    asm volatile("" : "=r"(wide));
    PlayerBody *player = this->body;
    s32 left = --updatesToFly;
    if (left > 0)
        return 0;
    if (left == 0) {
        setVelocity(player, 0);
        serial = newSerial();
        f32 distance = kungfu->hasPower() ? 50.0f : 35.0f;
        AimList *targets = &kungfu->targets;
        Vector way = scale(direction, distance);
        Vector place = (Vector)placeOf(player);
        Vector aim = add(add(place, way), (Vector)makeVec(0.0f, -15.0f, 0.0f, 0.0f));
        SearchCone cone((u128)place, (u128)direction, SEARCH_SHOOTABLE, distance, 60.0f * DEGREE);
        AimList_findTargets(targets, &cone, 1, 1);
        Target *target = AimList_choose(targets, 0);
        if (target)
            aim = add((Vector)target->position, (Vector)makeVec(0.0f, -5.0f, 0.0f, 0.0f));
        Vector heading;
        splitWay(subtract(aim, place), heading, distance);
        direction = heading;
        f32 seconds = 0.25f;
        PlayerBody_startPush(player, heading, easeInOutEarly, distance, seconds);
        rise.time = lesser(0.0f, seconds);
        rise.value = 0.0f;
        rise.start = 0.0f;
        rise.duration = seconds;
        rise.end = getY(subtract(aim, place));
        rise.curve = easeIn;
        f32 turn = 900.0f * DEGREE;
        asm("" : "+f"(turn)); /* matching device: loaded before the direction. */
        Heading_turnTo(&player->mover.facing, (u128)direction, turn);
        /* matching device: this 0 stays in f21, and the seconds are kept across the call. */
        register f32 zero asm("$f21");
        asm volatile("" : "=f"(zero) : "0"(0.0f), "f"(seconds));
        f32 up = getY(direction);
        player->mover.tilt.curve = up > zero ? easeBump : easeLinear;
        f32 none = 0.0f;
        player->mover.tilt.time = none;
        player->mover.tilt.value = none;
        player->mover.tilt.start = none;
        player->mover.tilt.end = up * (-80.0f * DEGREE);
        player->mover.tilt.duration = 0.15f;
        player->mover.tilt.time = lesser(none, 0.15f);
        PlayerEffects_say(&player->effects, VOICE_LINE(42));
        PlayerEffects_playSoundAtBody(&player->effects, KICK_SOUND);
        kungfu->hitSounds[0] = KICK_HIT_SOUND;
        kungfu->hitSounds[1] = 0;
        /* matching device: read as an integer, before the stores. */
        PlayerBody_warnMonkeys(player, 2, (u128 &)direction);
        kungfu->startEffect();
    } else {
        kungfu->addHit(serial, 14.0f, 23.0f, costumeRow()->damageJump);
        if (Tween_getPart(&rise, rise.time) >= 0.8f) {
            if (pushIsOver(player)) {
                Vector way = scale(direction, 150.0f);
                u128 flat = withY((u128)way, 0.0f);
                player->stateFlags &= ~STATE_NO_FALL;
                HOLD_TWEEN(player->mover.velocity.flat, flat);
            }
        } else {
            f32 speed = Tween_update(&rise) * player->frameRate;
            player->mover.velocity.height.time = 0.0f;
            player->mover.velocity.height.duration = 0.0f;
            player->mover.velocity.height.start = player->mover.velocity.height.end = player->mover.velocity.height.value = speed;
        }
    }
    return 0;
}

inline KungfuPowerCharge::KungfuPowerCharge(KungfuCostume *worn)
    : PlayerState(NAME16("PowerCharge"), worn->player), kungfu(worn), step(&KungfuPowerCharge::begin), unknown_54(0),
      updatesToEnd(0)
{
}

inline PlayerState *KungfuPowerCharge::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = STATE_KEEPS_LANDING | STATE_STAYS_ON_GROUND | STATE_NO_GADGET;
    player->lookParts = 0;
    player->action = ACTION_CHARGE;
    PlayerBody_startSlide(player, -312.0f);
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "atk_w_09");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 8, 1.0f);
    unknown_64 = false;
    updatesToPower = (s32)(game_pictureRate * 0.05f);
    unknown_5C = (s32)(randomRange(0.3f, 0.45f) * game_pictureRate);
    updatesToEnd = updatesOf(40.499996f);
    cameras_shake(0.5f, 3.0f, 0.3f, 0.0f);
    screenGhost_start(0.8f, 0.5f);
    screenDarkness_start(0.5f, 0.6f);
    cameraPunch_start(0.25f, 2.0f, -5.0f);
    PlayerEffects *voice = &player->effects;
    PlayerEffects_say(voice, player_getCharacter() == 0 ? VOICE_LINE(49) : VOICE_LINE(43));
    step = &KungfuPowerCharge::charge;
    return PlayerState_updateAll(this);
}

/* After 0.05 seconds the player has the power for 600.5 frames, ten seconds. The action itself ends after 40.5 frames. */
inline PlayerState *KungfuPowerCharge::charge()
{
    PlayerBody *player = this->body;
    PlayerEffects *voice = &player->effects;
    if (--updatesToPower == 0) {
        const u128 *place = &PlayerBody_getModelMatrix(player)->position;
        EffectNumber started;
        simd::Octaword name = Octaword_fromText("fx_pl_kfu_powcharge");
        effects_playAt(&started, &name, *place);
        EffectAnchor *anchor = EffectHandle_following(&started);
        anchor->unknown_04 = 0;
        anchor->frames = -1;
        EffectHandle_following(&started)->position = place;
        boss_ColorFlash_start(player->model->node->color, kungfuPowerColors, 1.0f, 1.0f);
#ifndef VERSION_SCPS_15096
        ((ColorPlayer *)player->model->node->color)->unknown_24 = 0;
#endif
        PlayerEffects_playSound(voice, "COM3_KF_Spilit_Release");
        PlayerEffects_playSound(voice, "COM3_MJ_COM3mand_Shoot");
        kungfu->powerUpdates = updatesOf(600.49994f);
    }
    if (--updatesToEnd == 0)
        return playerState_createResting(player, 6, false);
    return 0;
}

/* The bowls come back. */
inline KungfuCatch::~KungfuCatch()
{
    if (theKungfuWeapon) {
        theKungfuWeapon->caught = false;
        theKungfuWeapon->updatesToMove = updatesOf(1.4999989f);
        theKungfuWeapon->showNet(false, false);
    }
}

/* The bowls turn into the net. In the air the player goes up once more, at 30 units per second. */
inline void KungfuCatch::beginApproach()
{
    PlayerBody *player = this->body;
    player->action = ACTION_ATTACK;
    PlayerBody_startSlide(player, -156.0f);
    const char *name;
    s32 air = PlayerBody_isInAir(player);
    (u8 &)inAir = air;
    if (air) {
        PlayerBody_bounce(player, 30.0f);
        name = "jp1_w_bst";
        player->stateFlags &= ~STATE_NO_FALL;
    } else {
        name = "bst_w_01";
    }
    PlayerEffects *voice = &player->effects;
    playMotion(player, name, 5, 1.0f);
    theKungfuWeapon->showNet(true, kungfu->hasPower());
    theKungfuWeapon->netStops = false;
    PlayerEffects_say(voice, VOICE_LINE(48));
    PlayerEffects_playSoundAtBody(voice, "COM3_HR_Dush_Jump1");
    cameras_shake(0.3f, 2.0f, 0.3f, 0.0f);
    PlayerEffects_makeStep(voice, 4);
    updatesToSound = 17;
    updatesToSearch = (s32)(game_pictureRate * 0.3f);
}

/* When the player has come down the motion goes on as the one on the ground. */
inline void KungfuCatch::land()
{
    PlayerBody *player = this->body;
    player->lookParts = 0;
    if (inAir && !PlayerBody_isInAir(player)) {
        playMotionFrom(player, "bst_w_01", 1.0f, PlayerBody_getMotionFrame(player), 0);
        inAir = false;
    }
}

/* After 0.3 seconds up to 4 monkeys within 25 units are caught, in all directions and up to 24 units above or below. */
inline s32 KungfuCatch::updateApproach()
{
    PlayerBody *player = this->body;
    if (--updatesToSound == 0)
        PlayerEffects_playSoundAtBody(&player->effects, "COM3_KF_Spilit_Release");
    if (--updatesToSearch == 0) {
        SearchCone cone;
        cone.direction = player->mover.facing;
        cone.tip = 0;
        cone.kinds = SEARCH_MONKEYS;
        cone.range = 25.0f;
        cone.angle = 180.0f * DEGREE;
        cone.height = 24.0f;
        if (PlayerBody_findCatchTargets(player, cone, 4, 19))
            return APPROACH_STRIKE;
    }
    land();
    return APPROACH_MAY_LEAVE;
}

/* What the net has reached is caught. */
inline s32 KungfuCatch::updateStrike()
{
    land();
    return STRIKE_CAUGHT;
}

/* One of three motions on the ground, or one of three others in the air. */
inline void KungfuCatch::beginSuccess()
{
    PlayerBody *player = this->body;
    scene.unknown_B4 = 1.0f;
    scene.unknown_B8 = 1.0f;
    const char *names[] = {"bst_w_03fu", "bst_w_03lu", "bst_w_03fu", "bst_w_03fd", "bst_w_03ld", "bst_w_03rd"};
    s32 which = Random_int(&gameRandom, 0, 3);
    if (PlayerBody_isInAir(player))
        which += 3;
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, names[which]);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 4, 1.0f);
    theKungfuWeapon->caught = true;
    theKungfuWeapon->updatesToMove = updatesOf(1.4999989f);
}

inline void KungfuCatch::updateSuccess(s32 stage, f32 left)
{
    land();
}

inline void KungfuCatch::beginRelease()
{
    playMotionFrom(body, "bst_w_01", 0.05f, 43.0f, 3);
    updatesToStop = (s32)((Random_int(&gameRandom, 2, 5) + 0.499999f) * game_pictureRate * 0.016666666f);
}

inline PlayerState *KungfuCatch::updateRelease()
{
    PlayerBody *player = this->body;
    if (--updatesToStop == 0)
        theKungfuWeapon->netStops = true;
    if (PlayerBody_isMotionOver(player))
        return PlayerStand_create(player, 8);
    return 0;
}

/* matching device: behind the numbers of kungfu_getAngle the original has a number 4 that no function uses. */
static const f32 unusedFour = 4.0f;

/* The angle of a point, counted from the first axis (atan2 with the arguments the other way round). */
extern "C" {
inline f32 kungfu_getAngle(f32 x, f32 y)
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
    asm("# %1" : "+f"(angle) : "i"(&unusedFour)); /* matching device: keeps the number, see above. */
    return angle;
}
}

/* The camera looks at the player from the front. */
inline void KungfuCatch::aimSuccess(FollowCamera *camera)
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
    HOLD_TWEEN(camera->yaw, wrapAngle(kungfu_getAngle(getZ(back), getX(back)) + scene.cameraYaw));
}

inline KungfuAction::~KungfuAction() {}

inline void KungfuAction::onPutOn()
{
    kungfu->selectGadget(0);
}

/* Every frame while the fighter can act. */
inline PlayerState *KungfuAction::chooseAttack()
{
    kungfu->spin.update();
    if (kungfu->hasPower())
        updatePower();
    return getAttack();
}

/* A shot from the front does nothing to a player who strikes or kicks. */
inline s32 KungfuAction::takeHit(Entity *source, s32 shape, const Hit *hit, s32 *answer)
{
    u128 now = inner->name;
    if ((sameNameAsWord(now, COMBO) || sameNameAsWord(now, JUMP_KICK)) && source && source->kind == ENTITY_SHOT) {
        PlayerBody *player = kungfu->player;
        Vector direction = hit->direction;
        if (getX(dotVec(direction, (Vector)player->mover.facing)) < 0.0f) {
            PlayerEffects_playShieldHit(&player->effects, (u128)hit->position, (u128)direction);
            *answer = REACTION_BLOCKED;
            return true;
        }
    }
    return false;
}

/* The button for catching comes first, then PowerCharge, then the kick or the combo. */
inline PlayerState *KungfuAction::getAttack()
{
    PlayerBody *player = this->body;
    PlayerState *next = 0;
    if (!(player->stateFlags & STATE_NO_GADGET)) {
        if (Costume_wantsToCatch(kungfu)) {
            next = KungfuCatch_create(kungfu);
        } else if (kungfu->powerUpdates <= 0 && kungfu->mayCharge()) {
            next = KungfuPowerCharge_create(kungfu);
        } else if (PlayerBody_hasInput(player, INPUT_SWING)) {
            if (PlayerBody_isInAir(player))
                next = KungfuJumpKick_create(kungfu);
            else
                next = KungfuCombo_create(kungfu);
        }
    }
    return next;
}

/* The power gets less. Every 20 updates an effect appears at the left or the right hand in turn. */
inline void KungfuAction::updatePower()
{
    PlayerBody *player = this->body;
    s32 part = kungfu->powerUpdates % 40;
    s32 joint;
    if (part != 0)
        joint = part == 20 ? JOINT_LEFT_HAND : 0;
    else
        joint = JOINT_RIGHT_HAND;
    if (joint) {
        PlayerEffects_playAtJoint(&player->effects, 0, joint, "fx_pl_kfu_powatk3", Random_float(&gameRandom, 0.4f, 0.7f));
#ifdef VERSION_SCPS_15096
        boss_ColorFlash_start(player->model->node->color, D_JP_0071E920, 1.0f, 1.0f);
        ((ColorPlayer *)player->model->node->color)->unknown_24 = 0;
#endif
    }
    if (--kungfu->powerUpdates == 0)
        boss_ColorFlash_stop(player->model->node->color);
}

/* The matrix that changes nothing. */
static inline MatrixRows identity()
{
    MatrixRows m;
    Matrix_construct(&m);
    VectorHalves zero = (VectorHalves)(s128)0;
    VectorHalves w = __builtin_mips5900_pcpyud(zero, (VectorHalves)__builtin_mips5900_prot3w((VectorWords)vf0));
    VectorHalves y = __builtin_mips5900_pcpyud(w, zero);
    m.row[3] = (u128)w;
    m.row[1] = (u128)y;
    VectorWords x = __builtin_mips5900_prot3w((VectorWords)y);
    VectorWords z = __builtin_mips5900_prot3w(x);
    m.row[0] = (u128)x;
    m.row[2] = (u128)z;
    return MatrixRows(m);
}

inline KungfuWeapon::KungfuWeapon(PlayerBody *owner)
    : Gadget(gadget_getModelName(BOWLS_MODEL), owner, GADGET_COSTUME)
{
    theKungfuWeapon = this;
    netShown = false;
    netMoved = false;
    caught = false;
    netStops = false;
    updatesToMove = 0;
    Model_createSimulations(model->object);
    const simd::Octaword name = gadget_getModelName(BOWLS_MODEL);
    ModelNode_load(&leftBowl, &name, &name, 1);
    Model_createSimulations(leftBowl.object);
    const simd::Octaword netName = gadget_getModelName(NET_MODEL);
    ModelNode_load(&net, &netName, &netName, 1);
    Model_createSimulations(net.object);
    MatrixRows still = identity();
    netEnd.row[3] = still.row[3];
    netEnd.row[1] = still.row[1];
    netEnd.row[0] = still.row[0];
    netEnd.row[2] = still.row[2];
}

inline KungfuCostume::~KungfuCostume() {}

inline KungfuPowerCharge::~KungfuPowerCharge()
{
    EffectAnchor *anchor = EffectHandle_following(&effect);
    anchor->frames = 0;
    anchor->unknown_04 = 0;
}

#endif
