/*
 * The costume "hro" (Cyber Ace). hero.h says what the hero can do; each attack is one class.
 *
 * All numbers of frames are frames of 1/60 second, distances are units of the game, angles radians. The damage is in the
 * table "costumeconfig" (ExdbCostumeConfig).
 */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/player/hero.h"
#include "motion_time.h"
#include "random_range.h"
#include "record_iterator.h"
#include "voice_line.h"

/* A color: red, green, blue, and how much of it is mixed into the model. */
struct StepColor {
    s128 value;

    StepColor(f32 r, f32 g, f32 b, f32 strength) { 
        s128 low, high;
        __asm__("ppacw %0,%1,%2" : "=r"(low) : "r"(g), "r"(r));
        __asm__("ppacw %0,%1,%2" : "=r"(high) : "r"(strength), "r"(b));
        value = (s128)__builtin_mips5900_ppacw((VectorWords)high, (VectorWords)low);
    }
    StepColor() : value(0) {}
};

/* One step of a series of colors for the model. */
struct ColorStep {
    StepColor color;
    s32 updates;                    /* how long; -1: this is the last one */
};

/* The camera of the player can turn to something. */
struct CameraTurner {
    virtual void virtual_00();
    virtual void virtual_04();
    virtual void virtual_08();
    virtual void lookAlong(s32, u128 direction, f32 speed); /* 0x0C */
};

/* What the player looks at: PlayerBody::lookParts. */
enum { LOOK_NOWHERE = 0, LOOK_ALL = 3 };

/* One more number of PlayerBody::action. */
static const PlayerAction ACTION_SPARK = (PlayerAction)39;

/* The same functions as in the player's own headers, with other types of the arguments. */
void ModelChains_add(void *chains, s32 number, ChainSetup set, s32) asm("ModelChains_add");

extern "C" {
void Entity_kill(Entity *);
void LineHit_construct(LineHit *hit, u128 from, u128 to, s32, s32, s32);
s32 sound_playAt(const Name32 *sound, u128 place, s32, s32, s32, s32, s32, f32 volume);
void BulletEntity_kill(Entity *);               /* ends it */
Entity *EntityHandle_get(EntityHandle *);      /* the object */
void boss_ColorFlash_start(void *colors, const ColorStep *steps, f32 speed, f32 strength);
void boss_ColorFlash_stop(void *colors);           /* the colors of the model end */
void PlayerEffects_playAtJoint(PlayerEffects *voice, EffectNumber *result, s32 joint, const char *effect, f32 size);
void cameraPunch_start(f32 seconds, f32, f32);  /* rays of light in the picture, probably */
void screenDarkness_start(f32 seconds, f32);       /* the picture gets brighter, probably */
void screenGhost_setRandomScale(f32 least, f32 most);    /* how much the blurred picture grows */
f32 PlayerBody_getLeftLength(PlayerBody *);                /* how far the left stick is pushed, 0 to 1 */
u128 PlayerBody_getRightDirection(PlayerBody *);               /* where the right stick was pushed to, in the world */
void PlayerBody_turnToRight(PlayerBody *, f32 speed);    /* turns the player to there */
void PlayerBody_turnToLeft(PlayerBody *, f32 speed);    /* turns the player to where the left stick points */
s32 PlayerBody_canJumpAgain(PlayerBody *);                /* the player is high enough for a second jump */
PlayerState *PlayerStand_create(PlayerBody *, s32 blendFrames);   /* Stand */
PlayerState *playerState_createLanded(PlayerBody *);            /* Stand, after a landing */
s32 PlayerBody_lookAt(PlayerBody *, Vector place);  /* the player looks at a place if it is in front */
void PlayerEffects_startLoop(PlayerEffects *voice, const char *sound, s32 channel);    /* a sound that can be ended */
void PlayerEffects_stopLoop(PlayerEffects *voice, s32 channel);   /* ends it */
u128 randomVectorZeroToOne();                       /* four random numbers from 0 to 1 */
void PlayerEffects_vibrate(PlayerEffects *voice, s32 motor, f32 strength);   /* the pad shakes, probably */
void PlayerEffects_addSmoke(PlayerEffects *voice, f32 chance);    /* sometimes an effect at one of the joints */
void PlayerBody_slowDown(PlayerBody *, f32 factor);   /* the player gets slower or faster along the ground */
void MotionPart_constructBetweenFrames(PlainMotionPart *, f32 direction, f32 first, f32 last);   /* a part of a motion */
void PlayerEffects_makeStep(PlayerEffects *voice, s32);       /* sound and dust of a landing */
void AimList_updateRatings(CatchList *, u128, u128, u8 dropsLost); /* looks where the targets are now */
void PlayerEffects_playShieldHit(PlayerEffects *voice, u128 place, u128 direction);    /* a shot is thrown back: effect and sound */
extern const f32 heroStickLevels[3];             /* 1, 2, 3 */
extern HeroWeapon *heroWeapon;
}

/* matching device: the same function with whole vectors as arguments. */
#define showEffect ((void (*)(EffectNumber *, const simd::Octaword *, u128, u128))effects_playScaled)

static inline void addHit(HitTest *hit)
{
    HitList *hits = D_00697CF8;
    HitList_add(hits, hit);
}

/* Where the chest of the player is. */
static inline u128 &chestOf(PlayerBody *player) { return ((Matrix *)&player->joints[JOINT_CHEST])->row[3]; }
/* The last place where the player stood on the ground, or below the player. */
static inline u128 &placeOnGround(PlayerBody *player) { return player->ground.origin; }
/* Where the player would come down. */
static inline u128 landingPlace(PlayerBody *player) { return player->ground.point; }
/* How high the player is over the ground. */
static inline f32 heightOverGround(PlayerBody *player) { return player->ground.distance; }
/* The y of a vector, or its low number. */
static inline f32 firstOf(u128 v)
{
    f32 x;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 heightOf(u128 v) { return firstOf((u128)__builtin_mips5900_prot3w((VectorWords)v)); }

/* The vector with 1 as its fourth number: a point. */
static inline u128 asPoint(u128 v)
{
    VectorWords high;
    __asm__("ppacw %0,%1,%2" : "=r"(high) : "r"(1.0f), "r"(v));
    high = __builtin_mips5900_prot3w(high);
    return (u128)__builtin_mips5900_pcpyld((VectorHalves)high, (VectorHalves)v);
}

/* v with a length of 1. The registers differ from those of normalize(). */
static inline Vector normalize2(Vector v)
{
    Vector square = __builtin_mips5900_vmul(15, v, v, v);
    square = __builtin_mips5900_vaddbc(11, square, square, 2, square);
    square = __builtin_mips5900_vaddbc(15, square, square, 4, square);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, square, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

/* The effect follows a point of the player until it is ended. */
static inline void followPoint(EffectNumber *effect, const u128 *point)
{
    EffectHandle_following(effect)->position = point;
}

static inline void keepRunning(EffectNumber *effect, s32 frames)
{
    EffectAnchor *anchor = EffectHandle_following(effect);
    anchor->frames = frames;
    anchor->unknown_04 = 0;
}

/* Puts the model of the weapon into the player's hand. */
void HeroWeapon::attach()
{
    PlayerBody *owner = player;
    PlayerBody_putOnJoint(owner, model, JOINT_RIGHT_HAND);
}

/* A wave that rises where a line meets the ground. `direction`: where it opens to. */
void Hero_raiseWave(u128 from, u128 to, u128 direction, f32 size)
{
    LineHit ray;
    EffectNumber wave;
    LineHit_construct(&ray, from, to, 0, 0, 0);
    if (ray.found) {
        size *= Random_float(&gameRandom, 0.8f, 1.0f);
        simd::Octaword effect = Octaword_fromText("fx_pl_hro_sonicwave");
        Vector sizes = scale((Vector)makeVec(1.0f, 1.0f, 1.0f, 0.0f), size);
        effects_playAlong(&wave, &effect, (Vector)ray.point, sizes, direction);
    }
}

BulletEntity_hro_laser *BulletEntity_hro_laser_create(HeroCostume *costume, AimList *targets, u128 position, u128 way,
                                                      s32 most, s32 count)
{
    return new BulletEntity_hro_laser(costume, targets, position, way, most, count);
}

/* The laser ends at the first object that it hits. */
void BulletEntity_hro_laser::onHitObject(Vector place, Vector way)
{
    Name32 sound = {"COM3_Rifle_Shoot"};
    sound_playAt(&sound, (u128)position, 0x40, 0x40, 0, 0, 0, 1.0f);
    BulletEntity_kill(this);
}

/* A new laser starts at the wall in the opposite direction, turned back like light by a mirror, but only along the ground: up and
 * down it goes on as before. `always`: also from behind. Returns whether there is a new one. */
s32 BulletEntity_hro_laser::jumpBack(u128 way, u128 normal, u8 always)
{
    s32 jumped = 0;
    Vector v = (Vector)way;
    if (jumps < mostJumps) {
        Vector zero = __builtin_mips5900_vsub(15, vf0, vf0, vf0);
        Vector back = __builtin_mips5900_vsub(15, zero, v, zero);
        f32 part = getX(dotVec(back, (Vector)normal));
        if (always || 0.0f < part) {
            Vector flat = (Vector)withY(normal, 0.0f);
            Vector change = scale(scale(flat, part), 2.0f);
            Vector direction = __builtin_mips5900_vadd(15, v, change, change);
            f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, dotVec(direction, direction), 1));
            direction = scale(direction, inverse);
            Vector start = __builtin_mips5900_vsub(15, position, v, position);
            ++jumps;
            BulletEntity_hro_laser_create(costume, 0, (u128)start, (u128)direction, mostJumps, jumps);
            jumped = 1;
        }
    }
    Entity_kill(this);
    return jumped;
}

/* Raises a wave from the ground under the laser. The picture shakes only for the first laser, not after it has jumped back.
 * updatesToWave is below 0 afterwards, so that no second wave comes, whatever wavesLeft says. */
void BulletEntity_hro_laser::onGone()
{
    if (wavesLeft > 0 && --updatesToWave == 0) {
        Entity *flying = EntityHandle_get(&shot);
        Vector place = *(Vector *)&((BulletEntity_Weapon *)flying)->position;
        Vector below = __builtin_mips5900_vadd(15, place, (Vector)makeVecHighFirst(0.0f, -25.0f, 0.0f, 0.0f), place);
        Hero_raiseWave((u128)place, (u128)below, (u128)direction, 1.0f);
        if (jumps == 0)
            cameras_shake(0.4f, 2.0f, 0.4f, 0.0f);
        updatesToWave -= 12;
        --wavesLeft;
    }
}

static inline ChainSetup makeChainSetup(s32 count, const ChainLink *links, const char *prefix, const char *root, u128 offset,
                                    u128 up, f32 gain, f32 stretch)
{
    ChainSetup set;
    set.count = count;
    set.links = links;
    set.prefix = prefix;
    set.root = root;
    set.offset = offset;
    set.up = up;
    set.gain = gain;
    set.stretch = stretch;
    /* matching device: a second local keeps the retail copy between the two parameter blocks. */
    ChainSetup result = set;
    return result;
}

/* (0, 1, 0). */
static inline u128 upwards()
{
    /* matching device: read one operand of each step through a copy of vf0. */
    Vector base = vf0;
    Vector v;
    v = __builtin_mips5900_vsub(13, base, vf0, v);
    v = __builtin_mips5900_vaddbc(2, base, vf0, 8, v);
    return (u128)v;
}

/* The second player wears a wig in this costume: twelve joints of the hair and twelve of the ribbons swing. */
void HeroCostume::addHair()
{
    if (player_getCharacter() == 1) {
        {
            const ChainLink links[] = {
                { "l1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f },
                { "l2", 0, 0.3f, 1.0f, 1.1f, 0, 0.0f },
                { "l3", 1, 0.2f, 0.9f, 1.1f, 0, 0.0f },
                { "l4", 2, 0.11f, 0.8f, 1.2f, 0, 0.0f },
                { "l5", 1, 0.22f, 0.9f, 1.1f, 0, 0.0f },
                { "l6", 4, 0.15f, 0.8f, 1.2f, 0, 0.0f },
                { "l7", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f },
                { "l8", 6, 0.3f, 1.0f, 1.1f, 0, 0.0f },
                { "l9", 7, 0.3f, 0.9f, 1.1f, 0, 0.0f },
                { "l10", 8, 0.15f, 0.8f, 1.2f, 0, 0.0f },
                { "l11", 7, 0.2f, 0.9f, 1.1f, 0, 0.0f },
                { "l12", 10, 0.12f, 0.8f, 1.2f, 0, 0.0f },
            };
            void *chains = player->model->chains;
            ModelChains_add(chains, 0, makeChainSetup(12, links, "jnt_hair_", "jnt_head", (u128)makeVec(0.0f, -3.0f, 0.0f, 0.0f),
                                                  upwards(), 1.39626324f, 0.0f), 0);
        }
        {
            const ChainLink links[] = {
                { "lb1", -1, 0.5f, 1.0f, 1.0f, 0, 0.0f },
                { "lb2", 0, 0.3f, 1.0f, 1.0f, 0, 0.0f },
                { "lb3", 1, 0.25f, 1.0f, 1.0f, 0, 0.0f },
                { "lb4", 2, 0.15f, 1.0f, 1.0f, 0, 0.0f },
                { "lt1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f },
                { "lt2", 4, 0.2f, 0.9f, 1.2f, 0, 0.0f },
                { "rb1", -1, 0.5f, 1.0f, 1.0f, 0, 0.0f },
                { "rb2", 6, 0.4f, 1.0f, 1.0f, 0, 0.0f },
                { "rb3", 7, 0.3f, 1.0f, 1.0f, 0, 0.0f },
                { "rb4", 8, 0.15f, 1.0f, 1.0f, 0, 0.0f },
                { "rt1", -1, 1.0f, 1.0f, 1.0f, 0, 0.0f },
                { "rt2", 10, 0.3f, 0.9f, 1.2f, 0, 0.0f },
            };
            void *chains = player->model->chains;
            ModelChains_add(chains, 1, makeChainSetup(12, links, "jnt_ribon_", "jnt_head", (u128)makeVec(0.0f, 3.0f, 0.0f, 0.0f),
                                                  upwards(), 2.79252648f, 0.0f), 0);
        }
    }
}

/* `trail`: gets the effect that the player draws behind. */
PlayerState *HeroDash_create(HeroCostume *costume, const DashStyle &style, u128 from, u128 direction, EffectNumber *trail)
{
    return new HeroDash(costume, style, from, direction, trail);
}

PlayerState *HeroAirDash_create(HeroCostume *costume, const DashStyle &style, u8 rolls)
{
    return new HeroAirDash(costume, style, rolls);
}

/* The dash that follows a jump: 150 units in 0.8 seconds. */
PlayerState *HeroAirDash_createLong(HeroCostume *costume, s32 rolls)
{
    DashStyle style(150.0f, 0.8f, 8, true, true, true, true, "fx_pl_hro_dash");
    return HeroAirDash_create(costume, style, (u8)rolls);
}

/* matching device: the numbers of the two series are filled in when they are asked for the first time; the names of the
 * compiler's marks for that are given here. */
asm("heroFlashStepsReady = _ZGVZ18Hero_getFlashStepsE5steps");
asm("heroCatchStepsReady = _ZGVZ18Hero_getCatchStepsE5steps");

/* The model flashes black and white when a laser or a spark goes off. */
extern "C" const ColorStep *Hero_getFlashSteps()
{
    static const ColorStep steps[5] asm("heroFlashSteps") = {
        {StepColor(0.0f, 0.0f, 0.0f, 1.0f), 3},
        {StepColor(1.0f, 1.0f, 1.0f, 1.0f), 2},
        {StepColor(0.0f, 0.0f, 0.0f, 0.9f), 2},
        {StepColor(1.0f, 1.0f, 1.0f, 0.0f), 8},
        {StepColor(), -1},
    };
    return steps;
}

/* It is white and then blue while the player dashes to a monkey. */
extern "C" const ColorStep *Hero_getCatchSteps()
{
    static const ColorStep steps[5] asm("heroCatchSteps") = {
        {StepColor(1.0f, 1.0f, 1.0f, 0.5f), 10},
        {StepColor(0.3f, 0.2f, 1.0f, 0.6f), 30},
        {StepColor(0.4f, 0.2f, 1.0f, 0.4f), 50},
        {StepColor(0.1f, 0.05f, 1.0f, 0.3f), 15},
        {StepColor(1.0f, 1.0f, 1.0f, 0.0f), -1},
    };
    return steps;
}

PlayerState *HeroShootLaser_create(HeroCostume *costume, u128 from, bool afterDash)
{
    return new HeroShootLaser(costume, from, afterDash);
}

PlayerState *HeroSpark_create(HeroCostume *costume)
{
    return new HeroSpark(costume);
}

PlayerState *HeroCatch_create(HeroCostume *costume)
{
    return new HeroCatch(costume);
}

CostumeAction *HeroCostume_create(PlayerBody *player)
{
    return new HeroAction(player, new HeroCostume(player));
}

/* From here on: the functions that the original had inside the classes. */

inline HeroWeapon::HeroWeapon(PlayerBody *owner) : Gadget(gadget_getModelName("hro"), owner, GADGET_COSTUME)
{
    /* matching device: the object is noted after its members are set. */
    __asm__("" : "+m"(heroWeapon) : "m"(popSpeed));
    heroWeapon = this;
}

inline HeroWeapon::~HeroWeapon()
{
    heroWeapon = 0;
}

inline void HeroWeapon::setModelVisible(bool visible)
{
    ModelNode_setShown(model, visible);
}

/* Each jump makes the laser stronger. The first wave comes after a frame and a half; how many more were meant to follow is
 * random, 1 to 4. */
inline BulletEntity_hro_laser::BulletEntity_hro_laser(HeroCostume *owner, AimList *targets, u128 position, u128 way, s32 most,
                                                      s32 count)
    : BulletEntity("hro_laser", targets, position, way)
{
    const ExdbCostumeConfig *config = costumeRow();
    f32 limit = config->damageStand[2];
    f32 steps = count;
    register BulletParams *params asm("t4") = (BulletParams *)settings;
    /* matching device: the limit is read first, then the power, then the number for each jump. */
    __asm__("" : "+r"(config) : "m"(config->damageStand[1]));
    f32 power = params->power;
    mostJumps = most;
    f32 step = config->damageStand[1];
    updatesToWave = 0;
    f32 gain = step * steps;
    f32 sum = power + gain;
    f32 low;
    __asm__("min.s %0,%1,%2" : "=f"(low) : "f"(sum), "f"(limit));
    jumps = count;
    params->power = low;
    /* matching device: these keep the order of the stores. */
    __asm__("" : "+m"(mostJumps) : "m"(jumps), "r"(count));
    __asm__("" : "+r"(owner) : "m"(params->power), "m"(*(u8 *)this), "m"(mostJumps), "m"(jumps));
    costume = owner;
    __asm__("" : "+m"(costume) : "f"(low));
    static const Name32 text = {"COM3_KF_Spilit_Release"};
    Name32 sound;
    __asm__("" : "+m"(sound) : "f"(low));
    sound = text;
    sound_playAt(&sound, position, 0x40, 0x40, 0, 0, 0, 1.0f);
    flags = true;
    wavesLeft = Random_int(&gameRandom, 1, 5);
    updatesToWave = updatesOf(1.499998927116394f);
}

inline void BulletEntity_hro_laser::onHitWall(u128 way, Vector normal)
{
    jumpBack(way, (u128)normal, false);
}

/* The first player gets a gadget without a model, the second one the model "hro". The four thresholds of the stick counter
 * are not used. */
inline HeroCostume::HeroCostume(PlayerBody *owner)
    : Costume(owner, 1), targets(4)
{
    stick.pushes = 0;
    dashesLeft = 0;
    stick.value = 0.0f;
    stick.quietTime = 0.0f;
    stick.sincePush = 0.0f;
    stick.levels = 3;
    dashHit.radius = 0.0f;
    dashWait = 0.0f;
    stick.direction = 0;
    stick.longestPause = game_pictureTime * 15.0f;
    stick.levelStart = heroStickLevels;
    dashHit.center = 0;
    stick.methods = &StickCounter_table;
    stick.mode = 1;
    simd::Octaword name;
    playerFile_makePlayer(&name, COSTUME_HERO, 0);
    simd::Octaword file = name;
    body.models[0] = loadModel(&file);
    PlayerBody_setHold(owner, 0);
    addHair();
    Gadget *weapon;
    if (player_getCharacter() == 0)
        weapon = Hands_create(owner);
    else
        weapon = new HeroWeapon(owner);
    gadgets.items[0] = weapon;
}

inline HeroCostume::~HeroCostume() {}

inline HeroAction::~HeroAction() {}

inline void HeroAction::onPutOn()
{
    hero->selectGadget(0);
}

/* What the hero may do again: two dashes after every landing and in every jump. */
inline PlayerState *HeroAction::chooseAttack()
{
    PlayerBody *player = this->body;
    if (!PlayerBody_isInAir(player) || player->air == AIR_JUMP)
        hero->dashesLeft = 2;
    if (updatesPushed > 0 && PlayerBody_getLeftLength(player) >= 0.9f)
        updatesPushed++;
    else if (PlayerBody_hasInput(player, INPUT_MOVE_FREELY))
        updatesPushed = 1;
    else
        updatesPushed = 0;
    StickCounter *stick = &this->hero->stick;
    stick->update();
    HeroCostume *hero = this->hero;
    PlayerBody *owner = hero->player;
    hero->dashWait -= owner->frameTime;
    if (hero->dashWait > 0.0f && !PlayerBody_isInAir(owner))
        hero->dashWait = lesser(hero->dashWait, 0.2f);
    return getAttack();
}

/* While the player dashes, shots of others are thrown back. */
inline s32 HeroAction::takeHit(Entity *other, s32 shape, const Hit *hit, s32 *answer)
{
    if (sameNameAsWord(inner->name, ((Name16){"AirDash"}).name)) {
        if (other && other->kind == ENTITY_SHOT) {
            u128 direction = (u128)hit->direction;
            u128 place = (u128)hit->position;
            PlayerEffects_playShieldHit(&hero->player->effects, place, direction);
            *answer = 3;
            return 1;
        }
    }
    return 0;
}

/* matching device: a cone whose constructor takes the tip by reference. */
struct CatchCone : SearchCone {
    CatchCone(const u128 &tip, u128 axis, s32 what, f32 distance, f32 side, f32 upDown)
    {
        this->tip = tip;
        direction = axis;
        kinds = what;
        range = distance;
        angle = side;
        height = upDown;
    }
};

/* matching device: with this, both comparisons load the number. */
static inline s32 airModeOf(PlayerBody *player) { return player->air; }

/* The attack that the player asks for, or 0:
 *
 *   in a jump, the left stick pushed anew         a dash
 *   the button for catching                       to a monkey within 70 units and 40 degrees; without one a dash of 70 units
 *   the right stick                               the laser
 *   the right stick, at least 4 times in a row    the spark, only on the ground */
inline PlayerState *HeroAction::getAttack()
{
    PlayerBody *player = this->body;
    PlayerState *next = 0;
    if (!(player->stateFlags & STATE_NO_GADGET)) {
        if (hero->mayDash()) {
            if ((airModeOf(player) == AIR_JUMP || airModeOf(player) == AIR_SECOND_JUMP)
 && PlayerBody_canJumpAgain(player)
                && (updatesPushed >= 1 && updatesPushed <= 12) && !sameNameAsWord(inner->name, ((Name16){"AirDash"}).name)) {
                next = HeroAirDash_createLong(hero, PlayerBody_isInAir(player));
            } else if (Costume_wantsToCatch(hero)) {
                if (PlayerBody_findCatchTargets(player, CatchCone(0, (u128)player->mover.facing, 1 << ENTITY_MONKEY, 70.0f, 40.0f * DEGREE, 40.0f), 4,
                                  19)) {
                    next = HeroCatch_create(hero);
                } else {
                    DashStyle style(70.0f, 0.4f, 8, false, false, true, true, "fx_pl_hro_getyou_dash");
                    next = HeroAirDash_create(hero, style, false);
                }
            }
        }
        if (!next) {
            if (PlayerBody_hasInput(player, INPUT_SWING))
                next = HeroShootLaser_create(hero, player->takeOffPosition, false);
            else if (hero->wantsSpark())
                next = HeroSpark_create(hero);
        }
    }
    return next;
}

/* The player does not get higher than 26 units over the place where the ground was left. */
inline void HeroCostume::limitHeight()
{
    PlayerBody *player = this->player;
    f32 highest = heightOf(player->takeOffPosition) + 26.0f;
    u128 place = placeOf(player);
    if (highest - heightOf(place) < 0.0f)
        setPlace(player, withY(place, highest));
}

/* The player starts at `from` at once. */
inline HeroDash::HeroDash(HeroCostume *owner, const DashStyle &how, u128 from, u128 to, EffectNumber *effect)
    : PlayerState(((Name16){"Dash"}).name, owner->player), costume(owner), step(&HeroDash::begin), style(how), direction(to),
      trail(clearWay(effect)), time(0.0f)
{
    costume->ground = from;
    costume->lastGround = from;
    camera.dash = this;
}

inline HeroDash::~HeroDash()
{
    /* matching device: as a byte, not as a bool. */
    *(u8 *)&body->letGo = false;
}

/* One of the two dashes is used up. The player turns, 600 degrees per second. */
inline PlayerState *HeroDash::begin()
{
    HeroCostume *costume = this->costume;
    PlayerBody *player = this->body;
    costume->dashesLeft--;
    if (!PlayerBody_isInAir(player))
        PlayerBody_leaveGround(player, AIR_SECOND_JUMP);
    else
        player->air = AIR_SECOND_JUMP;
    f32 seconds = style.seconds;
    /* matching device: these registers hold the beginning and the curve until they are stored. */
    register f32 begin asm("$f0") = lesser(0.0f, seconds);
    __asm__("" : "+f"(begin));
    way.time = begin;
    way.end = style.distance;
    updatesToStart = style.updatesBefore;
    way.duration = seconds;
    register f32 (*curve)(f32) asm("t7") = easeInOutEarly;
    __asm__("" : "+r"(curve));
    way.curve = curve;
    way.value = 0.0f;
    way.start = 0.0f;
    Heading_turnTo(&player->mover.facing, (u128)direction, 10.471973f);
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "dsh_s_run");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, updatesToStart + 4, 1.0f)->newest->tracks[0].once = 1;
    if (PlayerBody_isInAir(player))
        setVelocity(player, 0);
    PlayerEffects_playSoundAtBody(&player->effects, "COM3_HR_Idling");
    PlayerBody_startSlide(player, -312.0f);
    step = &HeroDash::run;
    return PlayerState_updateAll(this);
}

static inline bool hasReached(f32 end, f32 now) { return end <= now; }

static inline u128 opposite(Vector v)
{
    Vector zero = __builtin_mips5900_vsub(15, vf0, vf0, zero);
    zero = __builtin_mips5900_vsub(15, zero, v, zero);
    return (u128)zero;
}

/* The hit of this frame: a sphere around the chest that gets smaller on the way. */
inline void HeroDash::hitAround(PlayerBody *player)
{
    f32 part = way.value / style.distance;
    Vector chest = (Vector)chestOf(player);
    Vector down = (Vector)makeVecHighFirst(0.0f, -5.0f, 0.0f, 0.0f);
    HeroCostume *costume = this->costume;
    HitSphere *hit = &costume->dashHit;
    chest = __builtin_mips5900_vadd(15, chest, down, chest);
    hit->center = (u128)chest;
    costume->dashHit.radius = (1.0f - part * 0.5f) * 10.0f;
    addHit(new DashHit(this->costume->player, serial, costumeRow()->damageSpecial[0], hit, style.hitsMonkeys));
}

/* The dash goes on until style.distance is reached, or ends at a wall: then the player cannot dash again before landing. The hit
 * is a sphere around the chest, 10 units at the start and 5 at the end. */
inline PlayerState *HeroDash::run()
{
    s32 done = 0;
    PlayerBody *player = this->body;
    if (--updatesToStart <= 0) {
        if (updatesToStart == 0) {
            cameras_shake(0.4f, 3.0f, game_pictureTime * 40.0f, 0.0f);
            EffectNumber *trail = this->trail;
            EffectNumber started;
            simd::Octaword effect = Octaword_fromText(style.effect);
            Vector ground = (Vector)costume->ground;
            Vector point = __builtin_mips5900_vadd(15, ground, (Vector)makeVecHighFirst(0.0f, 13.0f, 0.0f, 0.0f), ground);
            u128 size = (u128)makeVecHighFirst(1.0f, 1.0f, 1.0f, 0.0f);
            effects_playAlong(&started, &effect, point, (Vector)size, opposite((Vector)direction));
            *trail = started;
            EffectHandle_following(this->trail)->position = &chestOf(player);
            keepRunning(this->trail, -1);
            EffectHandle_playback(this->trail)->unknown_01 = true;
            PlayerEffects_playSoundAtBody(&player->effects, "COM3_HR_Dush_Jump1");
        } else {
            if (style.staysNearGround)
                costume->stayNearGround();
            if (hasReached(player->push.duration, player->push.time)) {
                f32 distance = Tween_update(&way);
                Vector speed = scale((Vector)direction, distance);
                speed = scale(speed, player->frameRate);
                setVelocity(player, (u128)speed);
            }
            /* matching device: the address is taken before the comparison. */
            register Tween *track asm("a0") = &way;
            if (hasReached(way.duration, way.time)) {
                if (hasReached(player->push.duration, player->push.time))
                    done = 1;
            } else if (style.endsEarly && hasReached(0.3f, Tween_getPart(track, way.time))
                       && (!PlayerBody_hasInput(player, INPUT_MOVE) || PlayerBody_hasInput(player, INPUT_AIM))) {
                EffectHandle_following(this->trail)->frames = 0;
                done = 1;
            } else {
                hitAround(player);
            }
        }
    }
    if (time >= 0.2f) {
        Mover *track = &player->mover;
        /* matching device: the address is taken before the ray and kept. */
        __asm__("" : "+r"(track));
        Vector place = (Vector)placeOf(player);
        Vector start = add(place, (Vector)makeVecHighFirst(0.0f, 8.0f, 0.0f, 0.0f));
        Vector end = add(start, scale((Vector)player->mover.facing, 8.0f));
        LineHit wall;
        LineHit_construct(&wall, (u128)start, (u128)end, 0, 0, 0);
        if (wall.found) {
            EffectNumber started;
            simd::Octaword effect = Octaword_fromText("fx_pl_hro_spark01");
            done = 1;
            effects_playAlong(&started, &effect, (Vector)wall.point, (Vector)makeVec(1.0f, 1.0f, 1.0f, 0.0f), wall.normal);
            cameras_shake(0.4f, 3.0f, 0.3f, 0.0f);
            /* this effect has its color where others have their size */
            EffectHandle_placement(this->trail)->size = (u128)makeVec(0.05f, 0.4f, 0.05f, 0.0f);
            EffectHandle_following(this->trail)->frames = 0;
            PlayerEffects_playSoundAtBody(&player->effects, "COM2_HipAttack");
            PlayerEffects_say(&player->effects, 23);
            HOLD_TWEEN(player->mover.velocity.flat, 0);
            HOLD_TWEEN(player->mover.velocity.height, 0.0f);
            Mover_reset(track);
            costume->dashWait = 999999.0f;
        }
    }
    costume->findGround();
    time += game_pictureTime;
    return done ? PlayerDummy_create() : 0;
}

/* The camera looks at a point 20 units over the player, from a height of 35 and a distance of 60. */
inline void DashCamera::aim(FollowCamera *camera)
{
    camera->settings.flags &= ~0x40;
    camera->settings.lookRate = 5.0f;
    camera->settings.heightRate2 = 4.0f;
    camera->settings.distance = 60.0f;
    camera->settings.distanceRate = 10.0f;
    camera->settings.lookHeight = 20.0f;
    camera->settings.height = 35.0f;
    camera->settings.lookRate2 = 2.0f;
    camera->settings.heightRate = 5.0f;
}

inline HeroAirDash::HeroAirDash(HeroCostume *owner, const DashStyle &how, s32 turnsOver)
    : PlayerState(((Name16){"AirDash"}).name, owner->player), costume(owner), step(&HeroAirDash::begin), style(how), updatesLeft(0),
      rolls(turnsOver), readyShown(false), shoots(false), time(0.0f), riseTime(0.0f)
{
}

/* Before the laser the turns of the model go back slowly; otherwise it stands upright at once. */
inline HeroAirDash::~HeroAirDash()
{
    PlayerBody *player = this->body;
    EffectHandle *shown;
    if (shoots) {
        f32 begin = lesser(0.0f, 0.3f);
        player->mover.lean.start = player->mover.lean.value;
        player->mover.lean.time = begin;
        player->mover.lean.end = 0.0f;
        player->mover.lean.duration = 0.3f;
        player->mover.lean.curve = easeInOutEarly;
        /* matching device: finish the stores before the address of the effect is taken. */
        __asm__ volatile("" ::: "memory");
        shown = &ready;
    } else {
        Mover *place = &player->mover;
        /* matching device: the address of the effect is taken after that of the place. */
        __asm__ volatile("" ::: "memory");
        shown = &ready;
        Mover_reset(place);
    }
    if (EffectHandle_isAlive(shown))
        EffectHandle_stop(shown, 1);
}

/* A random number; the upper limit is handed over first. */
static inline f32 randomDown(f32 high, f32 low) { return Random_float(&gameRandom, low, high); }

static inline f32 choose(bool first, f32 a, f32 b) { return first ? a : b; }

/* The dash goes to where the left stick points, or ahead. Out of a jump the player turns over once, sometimes (1 of 3) twice. */
inline PlayerState *HeroAirDash::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = STATE_NO_GADGET | STATE_NO_FALL | STATE_NO_LEDGE;
    player->action = ACTION_ATTACK;
    if (*(bool *)&rolls)
        style.updatesBefore = 6;
    u128 from = placeOnGround(player);
    u128 to;
    if (PlayerBody_hasInput(player, INPUT_MOVE))
        to = PlayerBody_getLeftDirection(player);
    else
        to = (u128)player->mover.facing;
    PlayerState_setInner(this, HeroDash_create(costume, style, from, to, &trail));
    Vector direction = (Vector)to;
    Vector back = __builtin_mips5900_vsub(15, vf0, vf0, vf0);
    Vector ahead = scale(direction, 20.0f);
    Vector place = (Vector)placeOf(player);
    Vector front = __builtin_mips5900_vadd(15, place, ahead, ahead);
    Vector down = (Vector)makeVecHighFirst(0.0f, -20.0f, 0.0f, 0.0f);
    back = __builtin_mips5900_vsub(15, back, direction, back);
    Vector below = __builtin_mips5900_vadd(15, front, down, direction);
    Hero_raiseWave((u128)front, (u128)below, (u128)back, 2.0f);
    player->leanFrames = 0;
    if (rolls) {
        f32 turn = choose(Random_int(&gameRandom, 0, 2), -6.28318453f, 6.28318453f);
        if (!Random_int(&gameRandom, 0, 3))
            turn += turn;
        player->mover.lean.end = turn;
        f32 rest = 0.0f, seconds = 0.6f;
        player->mover.lean.time = rest;
        player->mover.lean.value = rest;
        player->mover.lean.start = rest;
        player->mover.lean.duration = seconds;
        player->mover.lean.time = lesser(rest, seconds);
        player->mover.lean.curve = easeIn;
        player->mover.lean.way = ANGLE_AS_GIVEN;
        f32 middle = Random_float(&gameRandom, 6.0f, 8.0f);
        if (player_getCharacter() == 1)
            middle -= 2.0f;
        player->mover.pivot = makeVec(rest, middle, rest, rest);
    }
    step = &HeroAirDash::dash;
    /* matching device: the reference keeps the last call from becoming a jump. */
    PlayerState *const &next = PlayerState_updateAll(this);
    return next;
}

/* The player is drawn 3 units higher. The right stick asks for the laser once the dash is over. */
inline PlayerState *HeroAirDash::aim()
{
    PlayerBody *player = this->body;
    player->mover.shift = Vector_withHeight(0, 3.0f);
    costume->limitHeight();
    if (innerChanged && PlayerBody_hasInput(player, INPUT_AIM)) {
        shoots = true;
        HeroCostume *costume = this->costume;
        return HeroShootLaser_create(costume, costume->ground, true);
    }
    return 0;
}

/* While the dash goes on. It ends early when the ground has been rising for 0.15 seconds. 0.15 seconds before its end an effect
 * shows that another one is possible. */
inline PlayerState *HeroAirDash::dash()
{
    PlayerBody *player = this->body;
    bool done = false;
    time += game_pictureTime;
    if (costume->mayDash() && style.seconds - 0.15f < time && !readyShown) {
        PlayerEffects_playAtJoint(&this->body->effects, &ready, 3, "fx_pl_hro_laser_charge", randomDown(1.0f, 0.7f));
        readyShown = true;
    }
    HeroCostume *costume = this->costume;
    f32 rise = getY(__builtin_mips5900_vsub(15, (Vector)costume->ground, (Vector)costume->lastGround, (Vector)costume->lastGround));
    if (heightOverGround(player) < 6.0f && rise > 0.05f) {
        f32 frameTime = player->frameTime;
        riseTime += frameTime;
        if (riseTime >= 0.15f) {
            done = true;
            Mover_reset(&player->mover);
            /* this effect has its color where others have their size */
            EffectHandle_placement(&trail)->size = (u128)makeVecHighFirst(0.1f, 0.4f, 0.1f, 0.0f);
            EffectHandle_following(&trail)->frames = 0;
        }
    } else {
        riseTime = 0.0f;
    }
    PlayerState *next;
    if (done || innerChanged) {
        step = &HeroAirDash::slowDown;
        next = PlayerState_updateAll(this);
    } else {
        next = aim();
    }
    return next;
}

/* The dash is over: a quarter of a unit per frame is left of the speed, and in the air 30 units per second upwards. */
inline PlayerState *HeroAirDash::slowDown()
{
    PlayerBody *player = this->body;
    PlainMotionClip motion;
    PlainMotionPart part;
    MotionPart_constructFromFrame(&part, 1.0f, 15.0f);
    playerMotion_make(&motion, "jp1_s", &part);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 12, 1.0f)->newest->tracks[0].once = 1;
    f32 rise = PlayerBody_isInAir(player) ? 30.0f : 0.0f;
    Vector speed = scale((Vector)player->mover.facing, 0.25f);
    speed = scale(speed, player->frameRate);
    setVelocity(player, withY((u128)speed, rise));
    f32 roll = player->mover.lean.value;
    player->mover.lean.time = 0.0f;
    player->mover.lean.start = roll;
    player->mover.lean.end = 0.0f;
    player->mover.lean.duration = 0.2f;
    player->mover.lean.time = lesser(0.0f, 0.2f);
    player->mover.lean.curve = easeInOutEarly;
    player->mover.lean.way = ANGLE_AS_GIVEN;
    if (costume->mayDash() && !readyShown) {
        PlayerEffects_playAtJoint(&this->body->effects, &ready, 3, "fx_pl_hro_laser_charge", Random_float(&gameRandom, 0.7f, 1.0f));
        readyShown = true;
    }
    s32 frames = 18;
    if (40.0f <= heightOverGround(player))
        frames = 50;
    updatesLeft = (s32)((frames + 0.499999f) * game_pictureRate * 0.016666666f);
    player->stateFlags &= ~STATE_NO_GADGET;
    step = &HeroAirDash::hover;
    return PlayerState_updateAll(this);
}

/* The player floats for 18 frames, or 50 if the ground is at least 40 units away, and then falls. The left stick, pushed anew,
 * starts the next dash. */
inline PlayerState *HeroAirDash::hover()
{
    PlayerBody *player = this->body;
    PlayerState *next;
    aim();
    PlayerBody_moveInAir(player);
    if (costume->mayDash() && PlayerBody_hasInput(player, INPUT_MOVE_FREELY))
        next = HeroAirDash_createLong(costume, true);
    else if (--updatesLeft == 0)
        next = PlayerFall_create(player, 1, 1.0f, player->mover.velocity.height.value);
    else
        next = aim();
    return next;
}

inline HeroShootLaser::HeroShootLaser(HeroCostume *owner, u128 from, s32 fromDash)
    : PlayerState(((Name16){"ShootLaser"}).name, owner->player), costume(owner), step(&HeroShootLaser::begin),
      afterDash(FlagOf(fromDash).flag), again(false), stickReleased(false)
{
    costume->ground = from;
    costume->lastGround = from;
}

/* The turns of the model go back in 0.4 seconds. */
inline HeroShootLaser::~HeroShootLaser()
{
    EffectHandle_remove(&charge);
    PlayerBody *player = this->body;
    f32 (*curve)(f32) = easeInOutEarly;
    /* matching device: from here on the fixed registers and the empty statements keep the order of the stores. */
    player->letGo = false;
    __asm__("" : "+r"(curve) : "m"(player->letGo) : "t7");
    register f32 zero asm("$f3") = 0.0f;
    __asm__("" : "+f"(zero));
    register f32 seconds asm("$f1") = 0.4f;
    player->mover.tilt.time = zero;
    __asm__("" : "+m"(player->mover.tilt.value), "+m"(player->mover.lean.value) : "r"(curve));
    register f32 pitch asm("$f2") = player->mover.tilt.value;
    register f32 roll asm("$f0") = player->mover.lean.value;
    register f32 begin asm("$f4");
    __asm__("min.s %0,%1,%2" : "=f"(begin) : "f"(zero), "f"(seconds));
    player->mover.tilt.start = pitch;
    player->mover.lean.time = begin;
    player->mover.lean.start = roll;
    player->mover.lean.curve = curve;
    player->mover.tilt.end = zero;
    player->mover.tilt.duration = seconds;
    player->mover.tilt.time = begin;
    player->mover.lean.end = zero;
    player->mover.lean.duration = seconds;
    __asm__("sw %1,%0" : "=m"(player->mover.tilt.curve) : "r"(curve), "f"(begin));
}

/* Every shot of a row begins here; it goes to where the right stick points. */
inline PlayerState *HeroShootLaser::begin()
{
    PlayerBody *player = this->body;
    u128 pushedTo = PlayerBody_getRightDirection(player);
    PlayerBody *owner = this->body;
    direction = pushedTo;
    player->leanFrames = 0;
    if (PlayerBody_isInAir(owner))
        step = &HeroShootLaser::aimInAir;
    else
        step = &HeroShootLaser::aimOnGround;
    return PlayerState_updateAll(this);
}

/* 0.1 seconds for the first shot, 0.3 for the next ones. Sparks fly from the feet, against the movement. */
inline PlayerState *HeroShootLaser::aimOnGround()
{
    PlayerBody *player = this->body;
#ifdef VERSION_SCPS_15096
    s32 *updates = &updatesLeft;
    u8 isNext = again;
    player->stateFlags = STATE_NO_GADGET | STATE_STAYS_ON_GROUND | STATE_KEEPS_LANDING;
    /* matching device: finish the statements above before the time is chosen. */
    __asm__ volatile("");
#else
    player->stateFlags = STATE_NO_GADGET | STATE_STAYS_ON_GROUND | STATE_KEEPS_LANDING;
    /* matching device: a wide number, so that the 1 below is not taken from this comparison. */
    s64 air = *(s32 *)&player->air;
    if (air == AIR_TAKE_OFF)
        *(s32 *)&player->air = AIR_NONE;
    s32 *updates = &updatesLeft;
    u8 isNext = again;
#endif
    f32 seconds = 0.3f;
    if (!isNext)
        seconds = 0.1f;
    /* matching device: the low byte is taken before the frame rate is read. */
    __asm__("andi %0,%0,0xff" : "+r"(isNext), "+r"(updates) : "m"(game_pictureRate) : "memory");
    *updates = (s32)(seconds * game_pictureRate);
    if (!isNext) {
        f32 speed = PlayerBody_getLeftLength(player) * 35.0f;
        PlayerBody_startPush(player, scale((Vector)withY(player->mover.velocity.flat.value, player->mover.velocity.height.value), player->frameTime),
                      easeOut, speed, 0.5f);
    }
    PlayerBody_turnToRight(player, 7.8539805f);
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "lsr_s_01");
    MotionPlayer *motions = MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 2, 1.5f);
    motions->newest->tracks[0].once = 1;
    PlayerEffects *voice = &this->body->effects;
    PlayerEffects_playAtJoint(voice, &charge, 8, "fx_pl_hro_laser_charge", 1.0f);
    PlayerEffects_playSoundAtBody(voice, "COM3_HR_Idling");
    Vector v = (Vector)withY(player->mover.velocity.flat.value, player->mover.velocity.height.value);
    Vector zero = __builtin_mips5900_vsub(15, vf0, vf0, vf0);
    v = __builtin_mips5900_vsub(15, zero, v, v);
    v = (Vector)withY((u128)v, 80.0f);
    v = scale(v, player->frameTime);
    Vector direction = scale(v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, dotVec(v, v), 1)));
    f32 size = Random_float(&gameRandom, 0.75f, 1.1f);
    EffectNumber sparks;
    const u128 *feet = &((Matrix *)&player->joints[0])->row[3];
    simd::Octaword effect = Octaword_fromText("fx_pl_hro_dash2");
    Vector sizes = scale((Vector)makeVecHighFirst(1.0f, 1.0f, 1.0f, 0.0f), size);
    ((void *(*)(EffectNumber *, simd::Octaword *, u128, u128, Vector))effects_playAlong)(&sparks, &effect, *feet, (u128)sizes, direction);
    keepRunning(&sparks, -1);
    followPoint(&sparks, feet);
    step = &HeroShootLaser::waitForCharge;
    return PlayerState_updateAll(this);
}

/* 0.15 seconds for the first shot, 0.3 for the next ones. After a dash the player turns over to the side of the shot. */
inline PlayerState *HeroShootLaser::aimInAir()
{
    PlayerBody *player = this->body;
    player->stateFlags = STATE_NO_GADGET | STATE_KEEPS_LANDING | STATE_NO_FALL;
    s32 *updates = &updatesLeft;
    /* matching device: the address of the counter is taken before the time is chosen. */
    __asm__("" : "+r"(updates));
    bool isNext = again;
    f32 seconds = 0.3f;
    if (!isNext)
        seconds = 0.15f;
    *updates = (s32)(seconds * game_pictureRate);
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "jp1_s_lsr2");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 30, 1.0f);
    PlayerBody_turnToRight(player, 10.471973f);
    if (afterDash) {
        f32 turn = getY(cross((Vector)player->mover.facing, (Vector)direction)) * 1.5707961f;
        f32 seconds = Random_float(&gameRandom, 0.3f, 0.8f);
        f32 begin = lesser(0.0f, seconds);
        f32 roll = player->mover.lean.value;
        player->mover.lean.curve = easeInOutEarly;
        player->mover.lean.end = turn;
        player->mover.lean.start = roll;
        player->mover.lean.time = begin;
        player->mover.lean.duration = seconds;
        f32 middle = Random_float(&gameRandom, 2.0f, 13.0f);
        u128 pivot = makeVec(0.0f, middle, 0.0f, 0.0f);
        afterDash = false;
        player->mover.pivot = pivot;
    }
    f32 speed = !again ? 100.0f : 25.0f;
    PlayerBody_startPush(player, scale((Vector)withY(player->mover.velocity.flat.value, player->mover.velocity.height.value), player->frameTime), easeOut,
                  speed, 0.5f);
    HOLD_TWEEN(player->mover.velocity.height, 6.0f);
    PlayerEffects *voice = &this->body->effects;
    PlayerEffects_playAtJoint(voice, &charge, 8, "fx_pl_hro_laser_charge", 1.0f);
    PlayerEffects_playSoundAtBody(voice, "COM3_HR_Idling");
    step = &HeroShootLaser::waitForCharge;
    return PlayerState_updateAll(this);
}

/* Until the laser is ready. If the stick goes on, it becomes a spark; if it was let go in a row of shots, there is no other
 * shot. */
inline PlayerState *HeroShootLaser::waitForCharge()
{
    HeroCostume *costume = this->costume;
    PlayerBody *player = this->body;
    if (costume->wantsSpark())
        return HeroSpark_create(this->costume);
    if (!PlayerBody_isInAir(player) && again && !PlayerBody_hasInput(player, INPUT_AIM))
        return PlayerStand_create(player, 8);
    if (--updatesLeft <= 0) {
        step = &HeroShootLaser::shoot;
        return PlayerState_updateAll(this);
    }
    return move();
}

/* The motion of the shot. In the air the player is lifted by 60 units per second. */
inline PlayerState *HeroShootLaser::shoot()
{
    PlayerBody *player = this->body;
    PlainMotionClip aim, shot, airShot, fall;
    if (!PlayerBody_isInAir(player)) {
        playerMotion_makeWhole(&aim, "lsr_s_03");
        playerMotion_makeWhole(&shot, "lsr_s_04");
        MotionPlayer *motions = MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &aim, 0, 1.0f);
        motions->newest->tracks[0].once = 1;
        MotionPlayer_queueMotion(motions, &shot, 0, 1.0f)->newest->tracks[0].once = 1;
        updatesLeft = (s32)(game_pictureRate * 0.22f);
    } else {
        playerMotion_makeWhole(&airShot, "jp1_s_lsr");
        playerMotion_makeWhole(&fall, "jp1_s_lsr2");
        MotionPlayer *motions = MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &airShot, 0, 1.0f);
        motions->newest->tracks[0].once = 1;
        MotionPlayer_queueMotion(motions, &fall, 10, 1.0f);
        HOLD_TWEEN(player->mover.velocity.height, 60.0f);
        updatesLeft = (s32)(game_pictureRate * 0.2f);
    }
    EffectNumber flash;
    simd::Octaword effect = Octaword_fromText("fx_pl_hro_laser_shoot");
    /* matching device: the compiler cannot make a zero of the type Vector, so the place is handed over as a number here. */
    typedef EffectNumber *StartEffect(EffectNumber *, const simd::Octaword *, u128 place, Vector size, u128 direction);
    ((StartEffect *)effects_playAlong)(&flash, &effect, 0, (Vector)makeVecHighFirst(1.0f, 1.0f, 1.0f, 0.0f), direction);
    keepRunning(&flash, 10);
    EffectHandle_following(&flash)->position = &muzzle;
    screenDarkness_start(0.4f, 0.2f);
    step = &HeroShootLaser::waitForLaser;
    return PlayerState_updateAll(this);
}

inline PlayerState *HeroShootLaser::waitForLaser()
{
    if (--updatesLeft == 0) {
        fire();
        step = &HeroShootLaser::recover;
        updatesLeft = (s32)(game_pictureRate * 0.3f);
        return PlayerState_updateAll(this);
    }
    return move();
}

/* 0.3 seconds after the shot: the next one while the stick is pushed. In the air the left stick, let go and pushed anew, starts a
 * dash. */
inline PlayerState *HeroShootLaser::recover()
{
    PlayerBody *player = this->body;
    if (--updatesLeft <= 0) {
        s32 shoots = true;
        if (!PlayerBody_isInAir(player)) {
            if (!PlayerBody_hasInput(player, INPUT_AIM))
                return PlayerStand_create(player, 8);
        } else {
            if (stickReleased && costume->mayDash() && PlayerBody_hasInput(player, INPUT_MOVE) && PlayerBody_canJumpAgain(player))
                return HeroAirDash_createLong(costume, true);
            shoots = PlayerBody_hasInput(player, INPUT_AIM);
        }
        if (shoots) {
            again = true;
            step = &HeroShootLaser::begin;
            /* matching device: the player is read after the stores. */
            __asm__("" : "+m"(this->body) : "m"(step), "m"(again));
            this->body->letGo = false;
            return PlayerState_updateAll(this);
        }
    }
    return move();
}

/* limitHeight with functions for the numbers of a vector. */
inline void HeroCostume::limitHeightByCalls(u128 position, f32 height)
{
    u128 place = Vector_withHeight(position, height);
    f32 highest = simd_getY(player->takeOffPosition) + 26.0f;
    if (highest - simd_getY(place) < 0.0f) {
        PlayerBody *player = this->player;
        place = Vector_withHeight(place, highest);
        setPlace(player, place);
    }
}

/* Every frame of a shot. In the air the player falls more slowly than usual. A player who lands goes on with the shot if it is
 * still being charged, otherwise it is over. */
inline PlayerState *HeroShootLaser::move()
{
    PlayerBody *player = this->body;
    place = placeOf(player);
    muzzle = chestOf(player);
    if (PlayerBody_isInAir(player)) {
        player->mover.shift = withY(0, 3.0f);
        PlayerBody_moveInAir(player);
        f32 limit = 359.639984f;
        /* matching device: the first number is stored before the place is read. */
        f32 &rise = player->mover.velocity.height.value;
        rise += 1.5f;
        rise = (rise >? -limit) <? limit;
        player->mover.velocity.height.duration = 0.0f;
        player->mover.velocity.height.time = 0.0f;
        HeroCostume *costume = this->costume;
        /* matching device: read in a way that may name the number above, so that it comes after it. */
        union Lanes { u128 all; f32 lane[4]; };
        const Lanes &position = *(const Lanes *)&costume->player->mover.position.flat.value;
        u128 place = position.all;
        player->mover.velocity.height.start = player->mover.velocity.height.end = rise;
        costume->limitHeightByCalls(place, costume->player->mover.position.height.value);
        this->costume->stayNearGround();
        if (!PlayerBody_hasInput(player, INPUT_MOVE))
            stickReleased = true;
        if (!PlayerBody_isInAir(player)) {
            PlayerState *next;
            if (step == &HeroShootLaser::waitForCharge) {
                step = &HeroShootLaser::aimOnGround;
                next = PlayerState_updateAll(this);
            } else {
                next = playerState_createLanded(player);
            }
            return next;
        }
    }
    return 0;
}

/* The laser goes to the first target within 350 units and 35 degrees; without one, along the direction of the stick. In the air
 * the camera and the player turn with it. */
inline void HeroShootLaser::fire()
{
    HeroCostume *costume = this->costume;
    PlayerBody *player = this->body;
    AimList *targets = &costume->targets;
    s32 inAir = PlayerBody_isInAir(player);
    SearchCone cone;
    Vector ahead = (Vector)direction;
    Vector from = (Vector)muzzle;
    Vector behind = __builtin_mips5900_vmulf(15, ahead, -15.0f, vf0);
    Vector tip = __builtin_mips5900_vadd(15, from, behind, vf0);
    cone.tip = (u128)tip;
    cone.direction = (u128)ahead;
    cone.kinds = 4;
    cone.range = 350.0f;
    cone.angle = 0.610865116f;
    cone.height = 60.0f;
    AimList_findTargets((CatchList *)targets, &cone, 1, 1);
    u128 way = direction;
    if (costume->targets.count > 0) {
        u128 place = *(u128 *)((u8 *)targets->items[0] + 0x20);
        Vector toTarget = normalize2(__builtin_mips5900_vsub(15, (Vector)place, (Vector)muzzle, vf0));
        way = (u128)toTarget;
        if (inAir)
            ((CameraTurner *)playerCamera_findInterface())->lookAlong(1, way, 1.04719734f);
        PlayerBody_lookAt(player, __builtin_mips5900_vadd(15, (Vector)place, (Vector)makeVecHighFirst(0.0f, 10.0f, 0.0f, 0.0f), vf0));
        player->lookParts = LOOK_ALL;
        player->lookHoldTime = inAir ? 2.0f : 0.7f;
    }
    player->mover.pivot = makeVecHighFirst(0.0f, 5.0f, 0.0f, 0.0f);
    f32 strength = inAir ? Random_float(&gameRandom, 2.5f, 3.5f) : 1.0f;
    /* matching device: these registers hold the two directions; the result takes the first one. */
    Vector facing = *(Vector *)&player->mover.facing, heading = (Vector)way;
    Vector side = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(facing, heading), heading, facing);
    f32 pitch = heightOf(way) * -1.39626324f * strength;
    s128 across = (s128)side;
    f32 roll = heightOf(across) * 0.436332256f * strength;
    f32 none = 0.0f;
    player->mover.tilt.time = none;
    player->mover.tilt.duration = 0.7f;
    player->mover.tilt.start = player->mover.tilt.value;
    player->mover.tilt.end = pitch;
    player->mover.tilt.time = lesser(none, 0.7f);
    player->mover.tilt.curve = easeBump;
    player->mover.tilt.way = ANGLE_AS_GIVEN;
    player->mover.lean.time = none;
    player->mover.lean.duration = 0.6f;
    player->mover.lean.start = player->mover.lean.value;
    player->mover.lean.end = roll;
    player->mover.lean.time = lesser(none, 0.6f);
    player->mover.lean.curve = easeBump;
    player->mover.lean.way = ANGLE_AS_GIVEN;
    if (!PlayerBody_isInAir(player))
        ((void (*)(PlayerBody *, u128, TweenCurve, f32, f32))PlayerBody_startPush)(player, way, easeOut, -8.0f, 0.3f);
    void *colors = player->model->node->color;
    boss_ColorFlash_start(colors, Hero_getFlashSteps(), 1.0f, 1.0f);
    PlayerEffects_say(&player->effects, inAir ? VOICE_LINE(46) : VOICE_LINE(44));
    cameraPunch_start(0.2f, 0.5f, 1.0f);
    cameras_shake(0.2f, 2.0f, 0.5f, 0.0f);
    BulletEntity_hro_laser_create(this->costume, targets, muzzle, direction, 3, 0);
}

inline HeroSpark::HeroSpark(HeroCostume *owner)
    : PlayerState(((Name16){"Spark"}).name, owner->player), costume(owner), step(&HeroSpark::begin)
{
}

inline HeroSpark::~HeroSpark()
{
    EffectHandle_stop(&charging, 0);
    EffectAnchor *anchor = EffectHandle_following(&charging);
    PlayerBody *player = this->body;
    /* matching device: the player is read before the effect is changed, its voice after that. */
    __asm__("" : "+r"(anchor) : "r"(player));
    anchor->unknown_04 = 0;
    anchor->frames = 0;
    PlayerEffects *voice;
    __asm__("addiu %0,%1,%2" : "=r"(voice) : "r"(player), "n"(0x3D0), "m"(anchor->frames), "m"(anchor->unknown_04));
    /* matching device: stored as a number, not as an enum, which keeps the order of the stores. */
    *(s32 *)&player->air = AIR_NONE;
    PlayerEffects_stopLoop(voice, 0);
    ModelNode_setMaterial((GadgetModel *)this->body->model->node, -1);
}

/* The player slides to a stop and gathers strength: the motion spr_s_01, at twice its speed. */
inline PlayerState *HeroSpark::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = STATE_NO_GADGET | STATE_KEEPS_LANDING | STATE_NO_FALL;
    player->lookParts = LOOK_NOWHERE;
    PlayerEffects *voice = &player->effects;
    player->action = ACTION_SPARK;
    PlayerBody_startSlide(player, -234.0f);
    PlayerBody_leaveGround(player, AIR_FALL);
    falls = true;
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "spr_s_01");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 0, 2.0f)->newest->tracks[0].once = 1;
    PlayerEffects_playAtJoint(voice, &charging, player_getCharacter() == 0 ? 3 : 8, "fx_pl_hro_laser_charge", 1.0f);
    PlayerEffects_startLoop(voice, "COM3_HR_Spark_Tame", 0);
    screenGhost_start(1.0f, 0.3f);
    screenDarkness_start(0.6f, 0.3f);
    step = &HeroSpark::waitForCharge;
    return PlayerState_updateAll(this);
}

/* The first burst comes when the motion is over. */
inline PlayerState *HeroSpark::waitForCharge()
{
    PlayerBody *player = this->body;
    PlayerBody_startSlide(player, -156.0f);
    PlayerBody_turnToLeft(player, 3.1415923f);
    if (PlayerBody_isMotionOver(player)) {
        level = 0;
        updatesToHit = 0;
        flash(true);
        strike(0, false);
        step = &HeroSpark::burst;
        return PlayerState_updateAll(this);
    }
    return 0;
}

/* The model trembles. Whenever the player has pushed the stick six times more, there is another burst; it ends when the motion is
 * over and the stick has been quiet for 0.25 seconds. */
inline PlayerState *HeroSpark::burst()
{
    PlayerBody *player = this->body;
    PlayerBody_turnToLeft(player, 3.1415923f);
    Vector random = (Vector)randomVectorZeroToOne();
    player->mover.shift = (u128)__builtin_mips5900_vmul(15, random, (Vector)makeVec(0.2f, 0.5f, 0.2f, 0.0f), random);
    if (updatesToHit > 0) {
        if (--updatesToHit == 0)
            strike(0, true);
    }
    if (costume->stick.pushes >= 6) {
        level++;
        flash(false);
        strike(level, false);
    }
    if (PlayerBody_isMotionOver(player) && costume->stick.sincePush > 0.25f && --level < 0) {
        PlainMotionClip motion;
        playerMotion_makeWhole(&motion, "spr_s_04");
        MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 0, 1.0f);
        step = &HeroSpark::stand;
        return PlayerState_updateAll(this);
    }
    if (falls) {
        PlayerBody_moveInAir(player);
        if (!PlayerBody_isInAir(player))
            falls = false;
    }
    return 0;
}

inline PlayerState *HeroSpark::stand()
{
    return PlayerStand_create(body, 8);
}

/* What a burst looks and sounds like; the first one is stronger. It gets a number of its own, so that everybody can be hit
 * again. */
inline void HeroSpark::flash(u8 first)
{
    PlayerBody *player = this->body;
    PlainMotionClip motion;
    if (first) {
        playerMotion_makeWhole(&motion, "spr_s_03");
        MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 0, 1.0f)->newest->tracks[0].once = 1;
    }
    f32 size = level ? randomRange(1.3f, 1.8f) : 1.75f;
    EffectNumber started;
    /* matching device: take the address of the number before the name is built. */
    EffectNumber *out = &started;
    simd::Octaword effect = Octaword_fromText("fx_pl_hro_spark01");
    showEffect(out, &effect, placeOf(player), (u128)makeVec(size, size, size, 0.0f));
    (EffectNumber &)charging = started;
    f32 strength;
    if (level == 0) {
        cameras_shake(-0.5f, 3.0f, 1.0f, 0.0f);
        strength = 3.0f;
        cameraPunch_start(0.4f, 15.0f, 10.0f);
        screenDarkness_start(0.8f, 0.4f);
        screenGhost_start(1.0f, 0.7f);
        PlayerEffects_say(&player->effects, VOICE_LINE(47));
        PlayerEffects_startLoop(&player->effects, "COM3_HR_Spark_Release", 0);
        PlayerEffects_playSoundAtBody(&player->effects, "COM3_KF_Spilit_Release");
    } else {
        strength = 1.0f;
        cameras_shake(0.2f, 3.0f, 0.7f, 0.0f);
        screenDarkness_start(0.4f, 0.1f);
        screenGhost_start(0.75f, 0.5f);
        const char *sound = randomUpTo(2.0f) != 0.0f ? "COM3_HR_Dush_Jump1" : "COM3_HR_Dush_Jump2";
        PlayerEffects_playSoundAtBody(&player->effects, sound);
    }
    void *colors = player->model->node->color;
    boss_ColorFlash_start(colors, Hero_getFlashSteps(), 1.0f, strength);
    s64 number = D_006A2F28++;
    serial = number;
    HeroCostume *costume = this->costume;
    costume->stick.value = 0.0f;
    StickCounter *stick = &costume->stick;
    stick->reset();
}

/* The smaller number, with the instruction for packed words. */
static inline s32 smallerOf(s32 a, s32 b)
{
    s128 smaller;
    s32 word;
    __asm__("pminw %0,%1,%2" : "=r"(smaller) : "r"(a), "r"(b));
    __asm__("sll %0,%1,0" : "=r"(word) : "r"(smaller));
    return word;
}

/* `hits`: this enemy is hit now, otherwise 0.12 seconds later. The power of a hit is 6. */
inline void HeroSpark::strikeOne(PlayerBody *player, Target *target, bool hits)
{
    Vector place = *(Vector *)((u8 *)target + 0x20);
    normalize2(__builtin_mips5900_vsub(15, place, (Vector)chestOf(player), vf0));   /* the game does not use this direction */
    if (hits) {
        spot.center = (u128)place;
        spot.radius = 5.0f;
        SphereHit *hit = new SphereHit(currentPlayer, serial, 6.0f, game_pictureTime, &spot);
        hit->low = false;
        addHit(hit);
    } else {
        updatesToHit = (s32)(game_pictureRate * 0.12f);
    }
}

/* Looks for up to four enemies within 30 units on all sides. `hits`: they get a hit of 6, whatever the table of damage says;
 * otherwise that comes 0.12 seconds later. The second number of each step is never used. */
inline void HeroSpark::strike(s32 strength, bool hits)
{
    SparkReach reaches = sparkReach;
    PlayerBody *player = this->body;
    HeroCostume *costume = this->costume;
    f32 *range = &reaches.level[smallerOf(strength, 2)].range;
    costume->stick.value = 0.0f;
    StickCounter *stick = &costume->stick;
    stick->reset();
    HeroCostume *owner = this->costume;
    u128 place = placeOf(player);
    u128 facing = *(u128 *)&player->mover.facing;
    SearchCone cone;
    cone.tip = place;
    cone.direction = facing;
    cone.kinds = 4;
    cone.range = *range;
    cone.angle = 3.14159226f;
    cone.height = 0.0f;
    AimList *targets = &owner->targets;
    AimList_findTargets((CatchList *)targets, &cone, -1, 1);
    s32 i = 0;
    if (owner->targets.count <= i)
        return;
    do {
        Target *target = targets->items[i];
        if (AimTarget_getEntity(target))
            strikeOne(player, target, hits);
        i++;
    } while (i < targets->count);
}

inline HeroCatch::HeroCatch(HeroCostume *owner)
    : CatchAction(owner->player), costume(owner), caught(0)
{
    /* matching device: the empty statements keep the order of the stores. */
    __asm__ volatile("");
    trail.serial = -1;
    __asm__ volatile("");
    reachTime = 0.0f;
    shoves = true;
    __asm__ volatile("");
    dashes = true;
    __asm__ volatile("");
    trail.index = -1;
    __asm__ volatile("");
    updatesLeft = 0;
    __asm__ volatile("");
    updatesToStrike = 0;
}

inline HeroCatch::~HeroCatch()
{
    Mover_reset(&body->mover);
    body->air = AIR_NONE;
}

/* matching device: one instruction for each limit keeps the number beside its use. */
static inline f32 atLeast(f32 a, f32 b)
{
    __asm__("max.s %0,%1,%2" : "=f"(a) : "f"(a), "f"(b));
    return a;
}
static inline f32 atMost(f32 a, f32 b)
{
    __asm__("min.s %0,%1,%2" : "=f"(a) : "f"(a), "f"(b));
    return a;
}

/* The root of the x of a vector. */
static inline f32 rootOf(Vector v)
{
    f32 r;
    __asm__("sll %0,%1,0" : "=r"(r) : "r"(v));
    /* matching device: the root starts after the two cycles that the number needs to arrive. */
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(r));
    return r;
}

/* The direction of a way; `distance` gets its length. */
static inline Vector directionOf(Vector way, f32 *distance)
{
    register Vector square asm("vf2");
    square = __builtin_mips5900_vmul(15, way, way, way);
    square = __builtin_mips5900_vaddbc(11, square, square, 2, square);
    square = __builtin_mips5900_vaddbc(15, square, square, 4, square);
    f32 inverse = __builtin_mips5900_vrsqrt(vf0, 8, square, 1);
    *distance = rootOf(square);
    inverse = __builtin_mips5900_vwaitq(inverse);
    return __builtin_mips5900_vmulf(15, way, inverse, way);
}

/* The larger number, with the instruction for packed words. */
static inline s32 largerOf(s32 a, s32 b)
{
    s128 larger;
    s32 word;
    __asm__("pmaxw %0,%1,%2" : "=&r"(larger) : "r"(a), "r"(b));
    __asm__("sll %0,%1,0" : "=&r"(word) : "r"(larger));
    return word;
}

/* The dash to the first monkey: 0.8 seconds for 100 units, but between 0.2 and 0.6. */
inline void HeroCatch::beginApproach()
{
    EffectNumber flash;
    PlayerBody *player = this->body;
    player->action = ACTION_ATTACK;
    player->lookParts = LOOK_ALL;
    scene.targetPosition = targetsOf(player)->items[0]->position;
    PlayerEffects_playSoundAtBody(&player->effects, "COM3_Glide_Cloth_Open");
    screenGhost_start(0.4f, 0.3f);
    screenGhost_setRandomScale(1.02f, 1.05f);
    u128 place = placeOf(player);
    Vector to = *(Vector *)&scene.targetPosition;
    /* matching device: the way and its square share this register. */
    register Vector work asm("vf2") = (Vector)place;
    work = __builtin_mips5900_vsub(15, to, work, work);
    /* matching device: the target stays in its register up to here. */
    __asm__("" : "+j"(work) : "j"(to));
    register Vector way asm("vf4") = work;
    work = __builtin_mips5900_vmul(15, work, work, work);
    work = __builtin_mips5900_vaddbc(11, work, work, 2, work);
    work = __builtin_mips5900_vaddbc(15, work, work, 4, work);
    f32 inverse = __builtin_mips5900_vrsqrt(vf0, 8, work, 1);
    f32 distance = rootOf(work);
    inverse = __builtin_mips5900_vwaitq(inverse);
    way = __builtin_mips5900_vmulf(15, way, inverse, way);
    u128 direction = (u128)way;
    PlayerEffects_say(&player->effects, VOICE_LINE(48));
    /* matching device: the direction stays in its register during the call above. */
    __asm__("" : "+r"(direction));
    simd::Octaword effect = Octaword_fromText("fx_pl_hro_laser_shoot");
    Vector point = __builtin_mips5900_vadd(15, (Vector)place, (Vector)makeVecHighFirst(0.0f, 8.0f, 0.0f, 0.0f), (Vector)place);
    effects_playAlong(&flash, &effect, point, (Vector)makeVecHighFirst(1.0f, 1.0f, 1.0f, 0.0f), direction);
    EffectHandle_playback(&flash)->unknown_01 = true;
    DashStyle style;
    HeroCostume *owner;
    style.endsEarly = false;
    style.distance = distance * 1.3f;
    /* matching device: the costume is read between the stores. */
    __asm__("lw %1,%2" : "+m"(style.unknown_0D), "=r"(owner) : "m"(costume), "m"(style.endsEarly));
    style.unknown_0D = false;
    style.staysNearGround = false;
    style.hitsMonkeys = false;
    style.seconds = atMost(atLeast(distance * 0.008f, 0.2f), 0.6f);
    style.updatesBefore = 8;
    style.effect = "fx_pl_hro_getyou_dash";
    PlayerState_setInner(this, HeroDash_create(owner, style, place, direction, &trail));
    updatesToStrike = updatesOf(8.499998f);
}

/* After 8 frames it is looked whether the monkeys are still there. */
inline s32 HeroCatch::updateApproach()
{
    PlayerBody *player = this->body;
    if (--updatesToStrike == 0) {
        AimList_updateRatings(targetsOf(player), 0, 0, 0);
        /* matching device: keep the player in its register here. */
        __asm__ volatile("" : : "r"(player));
        return player->targets->count > 0 ? APPROACH_STRIKE : APPROACH_FAILURE;
    }
    return APPROACH_GOES_ON;
}

static inline void turnTo(f32 &angle, f32 to) { angle = wrapAngle(to); }

/* Every monkey has a dash of its own; the first one is under way already. */
inline void HeroCatch::beginStrike()
{
    PlayerBody *player = this->body;
    CatchScene &scene = this->scene;
    turnTo(scene.cameraYaw, 0.0f);
    scene.cameraRoll = randomRange(-0.52359867f, 0.52359867f);
    bool onTheWay = dashes;
    if (!onTheWay) {
        u128 place = placeOf(player);
        f32 distance;
        DashStyle style;
        Vector to = *(Vector *)&scene.targetPosition;
        register Vector from asm("vf2") = (Vector)place;
        Vector gap = __builtin_mips5900_vsub(15, to, from, to);
        /* matching device: the place of the target is still needed here. */
        __asm__("" : "+j"(gap) : "j"(to));
        Vector way = directionOf(gap, &distance);
        u128 direction = (u128)way;
        PlayerEffects_say(&player->effects, VOICE_LINE(45));
        style.endsEarly = false;
        style.unknown_0D = false;
        style.seconds = 0.22f;
        style.distance = distance * 1.3f;
        style.effect = "fx_pl_hro_getyou_dash";
        style.updatesBefore = largerOf(8 - caught * 2, 0);
        style.staysNearGround = false;
        style.hitsMonkeys = false;
        PlayerState_setInner(this, HeroDash_create(costume, style, place, direction, &trail));
    }
    dashes = false;
    reachTime = 0.0f;
    void *colors = player->model->node->color;
    boss_ColorFlash_start(colors, Hero_getCatchSteps(), 1.0f, 1.0f);
    holds = false;
}

/* Fills in the name of an effect. */
static inline void setName(simd::Octaword *name, const char *text)
{
    ((void (*)(simd::Octaword *, const char *))Octaword_fromText)(name, text);
}

/* The rows of a matrix. */
struct Rows {
    s128 row[4];
};

/* The place with the height, for the functions below. */
static inline s128 raised(s128 v, f32 y)
{
    s128 low;
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return (s128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((VectorHalves)v, (VectorHalves)v), (VectorHalves)low);
}

/* The player is lifted over his place by this height; the rest of the vector is along the ground. */
static inline void setLiftTo(PlayerBody *player, s128 v, s128 flat)
{
    player->mover.offset.flat.time = player->mover.offset.flat.duration = 0.0f;
    *(s128 *)&player->mover.offset.flat.value = flat;
    *(s128 *)&player->mover.offset.flat.end = flat;
    *(s128 *)&player->mover.offset.flat.start = flat;
    f32 height = simd_getY((u128)v);
    HOLD_TWEEN(player->mover.offset.height, height);
}
static inline void setLift(PlayerBody *player, s128 v) { setLiftTo(player, v, raised(v, 0.0f)); }

/* The vector (x, y, z, w). */
static inline s128 packed(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw, xy;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (s128)__builtin_mips5900_ppacw((VectorWords)zw, (VectorWords)xy);
}

/* The same, the first pair first. */
static inline s128 packed2(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw, xy;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((VectorWords)zw, (VectorWords)xy);
}

/* v, turned around the vertical axis; matching device: the product takes the rows before they are stored. */
#define TURN_AROUND(angle, v, result) \
    Rows copy, turn; \
    Matrix_construct((Matrix *)&turn); \
    f32 s = fastSin(angle); \
    f32 c = fastCos(angle); \
    s128 x = packed2(c, 0.0f, -s, 0.0f); \
    s128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f); \
    s128 z = simd_Vector_make(s, 0.0f, c, 0.0f); \
    s128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f); \
    turn.row[0] = x; \
    turn.row[1] = y; \
    turn.row[2] = z; \
    turn.row[3] = w; \
    copy = turn; \
    Vector from = (v); \
    Vector result = __builtin_mips5900_vmulbc(15, (Vector)x, from, 1, from); \
    result = __builtin_mips5900_vmaddbc(15, result, (Vector)y, from, 2, result); \
    result = __builtin_mips5900_vmaddbc(15, result, (Vector)z, from, 4, result)

static inline Vector turnedAround(f32 angle, const Vector &v)
{
    TURN_AROUND(angle, v, sum);
    return __builtin_mips5900_vmaddbc(15, sum, (Vector)w, from, 8, from);
}

static inline Vector backwards(Vector v)
{
    Vector zero = __builtin_mips5900_vsub(15, vf0, vf0, zero);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

static inline Vector turnedBack(f32 angle, const Vector &v)
{
    TURN_AROUND(angle, backwards(v), sum);
    return __builtin_mips5900_vmaddbc(15, sum, (Vector)w, from, 8, from);
}

/* Until the player is within 5 units of the monkey, which has to happen in 0.42 seconds; then the player holds it for 0.45
 * seconds (0.2 less with each monkey, at least 0.1) and jumps off: to the next one, or over it if it was the last. */
inline s32 HeroCatch::updateStrike()
{
    PlainMotionClip motion;
    EffectNumber started;
    simd::Octaword effect;
    s32 done = 0;
    PlayerBody *player = this->body;
    CatchList *targets = targetsOf(player);
    s32 count = targets->count;
    if (!holds) {
        Target *target = targets->items[targets->current];
        if (target && AimTarget_getEntity(target)) {
            Vector place = (Vector)raised((s128)player->mover.position.flat.value, player->mover.position.height.value);
            Vector way = subtract((Vector)scene.targetPosition, place);
            Vector direction = normalize(way);
            player->mover.tilt.duration = 0.0f;
            player->mover.tilt.time = player->mover.tilt.duration;
            f32 pitch = getY(direction) * -1.91986191f;
            player->mover.tilt.start = player->mover.tilt.end = player->mover.tilt.value = pitch;
            s128 rise = packed(0.0f, 3.0f, 0.0f, 0.0f);
            setLift(player, rise);
            if (length(way) < 5.0f) {
                f32 used = caught * 0.2f;
                f32 holding = game_pictureRate * 27.499998f;
                f32 seconds = atLeast(0.45f - used, 0.1f);
                f32 updates = seconds * game_pictureRate;
                holds = true;
                updatesLeft = (s32)(holding * 0.016666666f);
                updatesToJump = (s32)updates;
                playerMotion_makeWhole(&motion, "jp1_s_lnet");
                MotionPlayer *motions = MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 4, 1.1f - seconds);
                Vector source = (Vector)raised((s128)player->mover.position.flat.value, player->mover.position.height.value);
                Vector down = (Vector)packed(0.0f, -10.0f, 0.0f, 0.0f);
                Vector start = __builtin_mips5900_vadd(15, source, down, start);
                start = __builtin_mips5900_vsub(15, *(Vector *)((u8 *)target + 0x20), start, start);
                motions->newest->tracks[0].once = 1;
                setLift(player, (s128)start);
                setName(&effect, "fx_pl_hro_getyou_catch");
                Vector above = add((Vector)scene.targetPosition, (Vector)packed(0.0f, 8.0f, 0.0f, 0.0f));
                showEffect(&started, &effect, (u128)above,
                              (u128)packed2(1.5f, 1.5f, 1.5f, 0.0f));
                EffectHandle_playback(&started)->unknown_01 = true;
                PlayerEffects_playSound(&player->effects, "COM3_MJ_COM3mand_Shoot");
                PlayerEffects_playSound(&player->effects, "COM3_MJ_COM3mand_Catch");
                effects_playFocusLines();
                cameras_shake(0.3f, 2.0f, 0.4f, 0.0f);
                screenGhost_start(0.3f, 0.3f);
                screenGhost_setRandomScale(1.1f, 1.2f);
                cameraPunch_start(0.3f, 6.0f, -4.0f);
                PlayerEffects_vibrate(&this->body->effects, 14, 0.55f);
                ++caught;
            }
        }
        reachTime += game_pictureTime;
        if (reachTime >= 0.42f) {
            PlayerState_deleteInner(this);
            return caught == 0 ? STRIKE_ESCAPED : STRIKE_CAUGHT;
        }
    } else {
        f32 factor = 0.5f;
        if (--updatesToJump >= 0) {
            factor = -0.05f;
            Mover *place = &player->mover;
            s128 none = 0, low, flat;
            /* matching device: a second 0 of its own; the first one stays in its register for the vector below. */
            __asm__("por %0,$0,$0" : "=r"(low) : : "a0");
            __asm__("pextlw %0,%2,%3" : "=r"(flat), "+r"(none) : "r"(0.0f), "r"(low));
            /* matching device: the register of this vector. */
            register VectorHalves held asm("t6") = __builtin_mips5900_pcpyud((VectorHalves)none, (VectorHalves)none);
            held = __builtin_mips5900_pcpyld(held, (VectorHalves)flat);
            setLiftTo(player, 0, (s128)held);
            if (updatesToJump == 0) {
                Mover_reset(place);
                ++scene.unknown_50;
                f32 height = randomRange(40.0f, 60.0f);
                if (caught >= count) {
                    f32 seconds = randomRange(0.4f, 0.45f);
                    f32 turning = seconds - 0.05f;
                    player->mover.tilt.start = player->mover.tilt.value;
                    player->mover.tilt.end = 3.05432582f;
                    player->mover.tilt.duration = turning;
                    player->mover.tilt.time = 0.0f;
                    player->mover.tilt.curve = easeBump;
                    player->mover.tilt.time = lesser(0.0f, turning);
                    player->mover.offset.height.time = 0.0f;
                    player->mover.offset.height.duration = seconds;
                    player->mover.offset.height.time = lesser(0.0f, seconds);
                    player->mover.pivot = packed(0.0f, 5.0f, 0.0f, 0.0f);
                    player->mover.offset.height.end = height;
                    player->mover.offset.height.curve = easeBump;
                    player->mover.offset.height.start = player->mover.offset.height.value = 0.0f;
                    PlayerEffects_addSmoke(&player->effects, 1.0f);
                    f32 angle = Random_float(&gameRandom, -1.04719734f, 1.04719734f);
                    Vector away = turnedBack(angle, *(const Vector *)&player->mover.facing);
                    setVelocity(player, 0);
                    PlayerBody_startPush(player, away, easeOut, 30.0f, 1.0f);
                    f32 x = getX(away);
                    /* matching device: the 0 is still needed here. */
                    __asm__("" : "+r"(none) : "r"((u128)away));
                    f32 z = firstOf((u128)__builtin_mips5900_pcpyud((VectorHalves)(u128)away, (VectorHalves)none));
                    u128 aside = (u128)packed(z, 0.0f, x, 0.0f);
                    for (s32 i = 0; i < 2; ++i) {
                        u128 direction = aside;
                        if (i) {
                            Vector back = backwards((Vector)aside);
                            direction = (u128)back;
                        }
                        EffectNumber *wave = &started;
                        setName(&effect, "fx_pl_hro_sonicwave");
                        s128 place = raised((s128)player->mover.position.flat.value, player->mover.position.height.value);
                        s128 size = packed(2.0f, 2.0f, 2.0f, 0.0f);
                        effects_playAlong(wave, &effect, (Vector)place, (Vector)size, direction);
                    }
                    Vector &chosen = side;
                    chosen = Random_int(&gameRandom, 0, 2) ? (Vector)aside : backwards((Vector)aside);
                    cameras_shake(0.4f, 2.0f, 0.4f, 0.0f);
                    screenGhost_start(0.4f, 0.5f);
                } else {
                    f32 seconds = randomRange(0.1f, 0.4f);
                    player->mover.offset.height.start = player->mover.offset.height.value = 0.0f;
                    player->mover.offset.height.duration = seconds;
                    player->mover.offset.height.time = 0.0f;
                    player->mover.offset.height.time = lesser(player->mover.offset.height.time, player->mover.offset.height.duration);
                    player->mover.offset.height.curve = easeBump;
                    player->mover.offset.height.end = height * 0.6f;
                    return STRIKE_CAUGHT;
                }
            }
        }
        PlayerBody_slowDown(player, factor);
        done = --updatesLeft == 0;
    }
    if (done) {
        PlayerState_deleteInner(this);
        return STRIKE_CAUGHT;
    }
    return STRIKE_GOES_ON;
}

/* The player comes down in a pose; the ground is reached after 26 frames. */
inline void HeroCatch::beginSuccess()
{
    PlayerBody *player = this->body;
    player->lookParts = LOOK_NOWHERE;
    PlainMotionClip fall;
    PlainMotionPart part;
    PlainMotionClip landing;
    MotionPart_constructBetweenFrames(&part, 1.0f, 1.0f, 11.0f);
    playerMotion_make(&fall, "chg_s_land", &part);
    MotionPart_constructFromFrame(&part, 1.0f, 10.0f);
    playerMotion_make(&landing, "chg_s_land", &part);
    MotionPlayer *motions = MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &fall, 3, 0.25f);
    motions->newest->tracks[0].once = 1;
    MotionPlayer_queueMotion(motions, &landing, 0, 1.5f)->newest->tracks[0].once = 1;
    PlayerEffects_say(&player->effects, VOICE_LINE(43));
    Mover_turnToCamera(&player->mover, 1.2217302f, 0.0f);
    updatesLeft = updatesOf(26.499998f);
    scene.unknown_B4 = 0.93f;
    scene.unknown_B8 = 0.93f;
}

/* The landing: dust, and three explosions in a row to one side, 20 to 30, 40 to 50 and 60 to 70 units away. */
inline void HeroCatch::updateSuccess(s32 stage, f32 left)
{
    PlayerBody *player = this->body;
    if (--updatesLeft == 0) {
        Mover_reset(&player->mover);
        if (heightOverGround(player) < 10.0f)
            setPlace(player, landingPlace(player));
        PlayerEffects_playSoundAtBody(&player->effects, "COM2_Landing_L");
        cameras_shake(-0.6f, 4.0f, 0.5f, 0.0f);
        f32 size = Random_float(&gameRandom, 0.6f, 0.8f);
        EffectNumber started;
        simd::Octaword effect;
        setName(&effect, "fx_pl_com_dress_landing");
        showEffect(&started, &effect, (u128)placeOf(player), (u128)makeVec(size, size, size, 0.0f));
        for (s32 i = 0; i < 3; ++i) {
            f32 angle = Random_float(&gameRandom, -0.34906581f, 0.34906581f);
            Vector direction = turnedAround(angle, side);
            Vector place = *(Vector *)&scene.targetPosition;
            f32 distance = i * 20 + Random_float(&gameRandom, 20.0f, 30.0f);
            /* matching device: these registers hold the way and the place of the monkey. */
            register Vector offset asm("vf2") = __builtin_mips5900_vmulf(15, direction, distance, direction);
            register Vector origin asm("vf3") = place;
            Vector point = __builtin_mips5900_vadd(15, origin, offset, offset);
            f32 radius = Random_float(&gameRandom, 0.3f, 0.6f);
            setName(&effect, "fx_com_explosion_m");
            showEffect(&started, &effect, (u128)point, (u128)makeVecHighFirst(radius, radius * 12.0f, radius, 0.0f));
            EffectHandle_playback(&started)->unknown_04 = i * 8 + Random_int(&gameRandom, 0, 5);
        }
        screenGhost_start(0.5f, Random_float(&gameRandom, 0.0f, 0.6f));
        screenGhost_setRandomScale(1.01f, 1.03f);
    }
    player->cameraShift = 0;
}

inline void HeroCatch::aimSuccess(FollowCamera *camera)
{
    f32 none = 0.0f;
    camera->settings.distance = 50.0f;
    camera->settings.distanceRate = 1.5f;
    camera->settings.lookHeight = 12.0f;
    camera->settings.lookRate = none;
    camera->settings.lookRate2 = none;
    camera->settings.heightRate = none;
    camera->settings.heightRate2 = none;
    camera->settings.height = none;
    camera->settings.roll = scene.cameraRoll;
    camera->settings.rollRate = 0.5f;
}

inline void HeroCatch::beginRelease()
{
    effects_playFocusLines();
}

inline void HeroCatch::aimRelease(FollowCamera *camera)
{
    f32 none = 0.0f;
    camera->settings.distance = 35.0f;
    camera->settings.distanceRate = 0.3f;
    camera->settings.lookHeight = 6.0f;
    camera->settings.height = none;
    camera->settings.lookRate = none;
    camera->settings.lookRate2 = none;
    camera->settings.heightRate = none;
    camera->settings.heightRate2 = none;
}

/* Nobody was caught: the player comes down. */
inline void HeroCatch::beginFailure()
{
    PlayerBody *player = this->body;
    boss_ColorFlash_stop(player->model->node->color);
    Mover_reset(&this->body->mover);
    landing = true;
    PlainMotionClip motion;
    PlainMotionPart part;
    MotionPart_constructBetweenFrames(&part, 1.0f, 1.0f, 16.0f);
    playerMotion_make(&motion, "chg_s_land", &part);
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 0, 0.8f)->newest->tracks[0].once = 1;
}

/* Every update makes the fall faster by 20 units per second. */
inline PlayerState *HeroCatch::updateFailure()
{
    PlayerBody *player = this->body;
    f32 limit = 359.63998f;
    player->mover.velocity.height.duration = 0.0f;
    f32 rise = ((player->mover.velocity.height.value + -20.0f) >? -limit) <? limit;
    /* matching device: the time is stored after the limits. */
    __asm__("" : "+f"(rise), "+m"(player->mover.velocity.height.time));
    player->mover.velocity.height.time = 0.0f;
    __asm__("" : "+f"(rise) : "m"(player->mover.velocity.height.time));
    player->mover.velocity.height.start = player->mover.velocity.height.end = player->mover.velocity.height.value = rise;
    if (landing && !PlayerBody_isInAir(player)) {
        PlayerEffects_makeStep(&player->effects, 4);
        landing = false;
    }
    if (PlayerBody_isMotionOver(player))
        return PlayerStand_create(player, 8);
    return 0;
}

/* The player turns, 20.9 radians per second, and may walk, jump or lie down at once; from frame 80 on the right stick counts. */
inline PlayerState *HeroCatch::updateRelease()
{
    PlayerBody *player = this->body;
    Mover_turnToCamera(&player->mover, 20.943947f, 0.0f);
    StateRequest request;
    s32 ways = REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_AIM | REQUEST_JUMP | REQUEST_LIE;
    /* matching device: the ways are chosen before the player's state is stored. */
    *(void **)&player->air = 0;
    request.flags = ways;
    request.frame = 80.0f;
    request.blendFrames = 16;
    return playerState_createFromInput(player, request);
}

/* Keeps the player within 300 units (along the ground) of the last place that findGround has found. Returns 1 when the player had
 * to be moved. */
inline s32 HeroCostume::stayNearGround()
{
    PlayerBody *player = this->player;
    f32 limit = 300.0f;
    /* matching device: the registers of the vectors are those of the original. */
    register Vector center asm("vf3") = *(Vector *)&ground;
    register Vector offset asm("vf1") = (Vector)placeOf(player);
    offset = __builtin_mips5900_vsub(15, offset, center, offset);
    u128 flat = withY((u128)offset, 0.0f);
    offset = (Vector)flat;
    /* matching device: the limit is taken after the way. */
    register s32 limitBits asm("t6");
    __asm__("qmfc2 %0,%1" : "=r"(limitBits) : "j"(limit), "j"(offset));
    f32 bound;
    __asm__("mtc1 %1,%0" : "=f"(bound) : "r"(limitBits));
    register Vector square asm("vf2") = __builtin_mips5900_vmul(15, offset, offset, offset);
    __asm__("" : "+j"(square) : "j"(offset));
    /* matching device: the limit leaves its register after the square is begun. */
    __asm__("" : "+j"(square) : "j"(offset));
    register Vector way asm("vf5");
    __asm__("qmtc2 %2,%0" : "=j"(way), "+j"(square) : "r"(flat), "f"(bound));
    square = __builtin_mips5900_vaddbc(11, square, square, 2, square);
    square = __builtin_mips5900_vaddbc(15, square, square, 4, square);
    register u128 squareBits asm("t4") = (u128)square;
    f32 squared;
    __asm__("sll %0,%0,0" : "+r"(squareBits));
    __asm__("mtc1 %1,%0" : "=f"(squared) : "r"(squareBits));
    if (__builtin_sqrtf(squared) > bound) {
        f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, square, 1));
        square = __builtin_mips5900_vmulf(15, way, inverse, square);
        offset = __builtin_mips5900_vmulf(15, square, limit, offset);
        offset = __builtin_mips5900_vadd(15, center, offset, offset);
        u128 edge = (u128)offset;
        setPlace(player, withY((u128)edge, player->mover.position.height.value));
        return 1;
    }
    return 0;
}

/* Looks for the ground up to 30 units below the player. */
inline void HeroCostume::findGround()
{
    PlayerBody *player = this->player;
    LineHit ray;
    u128 place = placeOf(player);
    Vector below = add((Vector)place, (Vector)makeVecHighFirst(0.0f, -30.0f, 0.0f, 0.0f));
    LineHit_construct(&ray, place, (u128)below, 0, 0, 0);
    if (ray.found) {
        u128 point = ray.point;
        VectorWords high;
        __asm__("ppacw %0,%1,%2" : "=r"(high) : "r"(1.0f), "r"(point));
        high = __builtin_mips5900_prot3w(high);
        lastGround = ground;
        /* matching device: first the old place, then the new one. */
        __asm__("" : "+m"(ground) : "m"(lastGround));
        ground = point;
        placeOnGround(player) = (u128)__builtin_mips5900_pcpyld((VectorHalves)high, (VectorHalves)point);
    }
}

/* A dash to a monkey does not hit monkeys and bosses. */
inline s32 DashHit::accepts(Entity *other)
{
    if (!hitsMonkeys && (other->kind == ENTITY_MONKEY || other->kind == ENTITY_BOSS))
        return 0;
    return 1;
}

inline void SparkCamera::aim(FollowCamera *camera)
{
    camera->settings.flags &= ~0x40;
}
