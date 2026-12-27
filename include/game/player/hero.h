#ifndef GAME_PLAYER_HERO_H
#define GAME_PLAYER_HERO_H

/*
 * The costume "hro" (Cyber Ace): a hero who runs fast, shoots a laser and dashes through enemies.
 *
 *   Dash          a dash along the ground or through the air (HeroDash). What it touches is hit with "damage_sp1".
 *   AirDash       the player dashes and then floats down (HeroAirDash). Two in a row, then the player has to land.
 *   ShootLaser    the right stick (HeroShootLaser): the laser jumps back from walls up to three times. "damage_std1", with each
 *                 jump "damage_std2" more, up to "damage_std3".
 *   Spark         the right stick pushed again and again (HeroSpark): everything around the player is hit
 *   Getyou        the button for catching (HeroCatch): a dash from monkey to monkey, up to four
 *
 * The names Dash, AirDash, ShootLaser and Spark are the original ones.
 */

#include "game/entity/BulletEntity_Weapon.h"
#include "game/gadgets/net.h"
#include "game/gadgets/slingshot.h"
#include "game/player/config.h"
#include "game/player/costume_base.h"
#include "game/player/stick_counter.h"

/* A sphere that begins empty. */
struct EmptySphere : HitSphere {
    EmptySphere()
    {
        center = 0;
        radius = 0.0f;
    }
};

/* The one model of a costume, as in ApeCostume. It is deleted together with the costume. */
struct ModelSlots {
    ModelHolder *models[1];

    ModelSlots();                   /* 00580D84 */
    ~ModelSlots();                  /* 00580FC4 */
};

struct HeroCostume : Costume {
    ModelSlots body;                /* 0x30 */
    AimList targets;                /* 0x34: up to four: who is shot at or hit by the spark */
    StickCounter stick;             /* 0x50: how often the right stick was pushed in a short time; 4 make a spark */
    HitSphere dashHit;              /* 0x90: where the dash hits */
    u128 ground, lastGround;        /* 0xB0: the ground below the player, now and in the last frame (findGround) */
    f32 dashWait;                   /* 0xD0: seconds until the player can dash again */
    s32 dashesLeft;                 /* 0xD4: until the player lands: 2, 1 or 0 */

    HeroCostume(PlayerBody *owner);
    virtual ~HeroCostume();

    void addHair();                 /* 00327618 */
    s32 stayNearGround();
    void findGround();
    /* matching device: the original calls this one, and it comes behind the attacks in the file. */
    inline void limitHeight() __attribute__((noinline));
    void limitHeightByCalls(u128 position, f32 height);
    /* The stick was pushed on often enough for a spark, and the player stands on the ground. */
    bool wantsSpark() const { return stick.pushes >= 4 && !PlayerBody_isInAir(player); }
    bool mayDash() const { return dashWait <= 0.0f && dashesLeft > 0; }
};                                  /* 0xE0 */

struct HeroAction : CostumeAction {
    HeroCostume *hero;              /* 0x38: the same as costume */
    s32 updatesPushed;              /* 0x3C: how long the left stick has been pushed: up to 12 a jump becomes a dash */

    HeroAction(PlayerBody *owner, HeroCostume *worn) : CostumeAction(owner, worn), hero((HeroCostume *)costume), updatesPushed(0) {}
    virtual ~HeroAction();
    virtual void onPutOn();
    virtual PlayerState *chooseAttack();
    virtual s32 takeHit(Entity *other, s32 shape, const Hit *hit, s32 *answer);

    PlayerState *getAttack();
};                                  /* 0x40 */

/* Matching device: the same value in a new register. */
template <class T> static inline T copied(T value)
{
    T copy;
    __asm__("" : "=r"(copy) : "0"(value));
    return copy;
}

/* Matching device: the low byte of a number, without a test for zero. */
union FlagOf {
    s32 word;
    bool flag;

    FlagOf(s32 value) : word(value) {}
};

/* What the second player has in the hand; the first one gets a gadget without a model instead. */
struct HeroWeapon : Gadget {
    HeroWeapon(PlayerBody *owner);
    virtual ~HeroWeapon();
    virtual void onSelect() {}
    virtual void attach();
    virtual void onUpdate() {}
    virtual void setModelVisible(bool visible);
};                                  /* 0x80 */

/* The laser. When it hits a wall another one starts there. */
struct BulletEntity_hro_laser : BulletEntity {
    HeroCostume *costume;           /* 0x80 */
    s16 mostJumps, jumps;           /* 0x84: how often it may jump back, how often it has */
    s16 wavesLeft;                  /* 0x88: waves that it raises from the ground while it flies */
    s32 updatesToWave;              /* 0x8C */

    BulletEntity_hro_laser(HeroCostume *owner, AimList *targets, u128 position, u128 way, s32 most, s32 count);
    virtual ~BulletEntity_hro_laser() throw() {}
    virtual void onHitWall(u128 way, Vector normal);
    virtual void onHitObject(Vector place, Vector way);
    virtual void onGone();          /* every frame while the laser flies */

    s32 jumpBack(u128 way, u128 normal, u8 always);
};                                  /* 0x90 */

/* How a dash goes. */
struct DashStyle {
    DashStyle() {}
    DashStyle(f32 units, f32 time, s32 before, bool ends, bool what, bool stays, bool monkeys, const char *trail)
    {
        distance = units;
        seconds = time;
        updatesBefore = before;
        endsEarly = ends;
        unknown_0D = what;
        staysNearGround = stays;
        hitsMonkeys = monkeys;
        effect = trail;
    }

    f32 distance;                   /* units */
    f32 seconds;
    s32 updatesBefore;              /* the player gets ready for so long */
    bool endsEarly;                 /* it ends after 30 % when the left stick is let go or the right one is pushed */
    bool unknown_0D;
    bool staysNearGround;           /* it does not go further than HeroCostume::stayNearGround allows */
    bool hitsMonkeys;               /* it hits monkeys and bosses as well, not only enemies and things */
    const char *effect;             /* what the player draws behind */
};

/* The view during a dash. */
struct DashCamera : CameraHook {
    struct HeroDash *dash;          /* 0x0C */

    DashCamera() : CameraHook(0x65) {}
    virtual ~DashCamera() {}
    virtual void aim(FollowCamera *camera);
};

/* The dash itself; it is always the child of another action. */
struct HeroDash : PlayerState {
    HeroCostume *costume;               /* 0x2C */
    PlayerState *(HeroDash::*step)();   /* 0x30: begin, then run */
    DashStyle style;                    /* 0x38 */
    s64 serial;                         /* 0x50: number of its hits; it is never set here */
    Tween way;                          /* 0x58: from 0 to style.distance */
    u128 direction;                     /* 0x70 */
    s32 updatesToStart;                 /* 0x80 */
    EffectNumber *trail;                /* 0x84: belongs to the parent */
    u8 unknown_88[4];
    f32 time;                       /* 0x8C: seconds */
    DashCamera camera;              /* 0x90 */

    HeroDash(HeroCostume *owner, const DashStyle &how, u128 from, u128 to, EffectNumber *effect);
    virtual ~HeroDash();
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *run();
    void hitAround(PlayerBody *player);

    /* matching device: cleared here, not by a constructor of the track, so that the compiler does not take its address. */
    EffectNumber *clearWay(EffectNumber *effect)
    {
        CLEAR_TWEEN(way);
        return effect;
    }
};                                  /* 0xA0 */

/* A dash, and after it the player floats for a moment. */
struct HeroAirDash : PlayerState {
    HeroCostume *costume;           /* 0x2C */
    PlayerState *(HeroAirDash::*step)(); /* 0x30: begin, dash, slowDown, float */
    DashStyle style;                /* 0x38 */
    s32 updatesLeft;                /* 0x4C: of floating */
    u8 rolls;                       /* 0x50: the player turns over once or twice */
    bool readyShown;                /* 0x51: an effect has shown that another dash is possible */
    bool shoots;                    /* 0x52: the laser follows */
    EffectHandle trail;             /* 0x54 */
    EffectHandle ready;             /* 0x58 */
    f32 time;                       /* 0x5C */
    f32 riseTime;                   /* 0x60: for how long the ground has been rising */

    HeroAirDash(HeroCostume *owner, const DashStyle &how, s32 turnsOver);
    virtual ~HeroAirDash();
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *dash();
    PlayerState *slowDown();
    PlayerState *hover();
    PlayerState *aim();
};                                  /* 0x70 */

/* A hit of the dash, new in every frame. */
struct DashHit : GadgetHit {
    bool hitsMonkeys;               /* 0x60 */

    DashHit(PlayerBody *owner, s64 number, f32 damage, HitSphere *place, bool monkeys)
        : GadgetHit(owner, number, damage, 0, place, place), hitsMonkeys(monkeys)
    {
        flags |= 2;
    }
    virtual s32 accepts(Entity *other);
};                                  /* 0x70 */

struct HeroShootLaser : PlayerState {
    HeroCostume *costume;           /* 0x2C */
    PlayerState *(HeroShootLaser::*step)();  /* 0x30: begin, aimOnGround or aimInAir, charge, shoot, fire, recover */
    s32 updatesLeft;                /* 0x38: of this step */
    bool afterDash;                 /* 0x3C: the player comes from a dash and turns over */
    bool again;                     /* 0x3D: it is not the first shot of a row */
    bool stickReleased;             /* 0x3E: the left stick was let go since the start: pushed again, it asks for a dash */
    u128 place;                     /* 0x40: of the player */
    u128 muzzle;                    /* 0x50: where the laser starts: the chest */
    u128 direction;                 /* 0x60 */
    EffectHandle charge;            /* 0x70 */

    HeroShootLaser(HeroCostume *owner, u128 from, s32 fromDash);
    virtual ~HeroShootLaser();
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *aimOnGround();
    PlayerState *aimInAir();
    PlayerState *waitForCharge();
    PlayerState *shoot();
    PlayerState *waitForLaser();
    PlayerState *recover();
    PlayerState *move();
    void fire();
};                                  /* 0x80 */

struct SparkCamera : CameraHook {
    SparkCamera() : CameraHook(0x65) {}
    virtual ~SparkCamera() {}
    virtual void aim(FollowCamera *camera);
};

/* Lightning around the player. The more often the stick is pushed, the longer it goes on. */
struct HeroSpark : PlayerState {
    HeroCostume *costume;               /* 0x2C */
    PlayerState *(HeroSpark::*step)();  /* 0x30: begin, charge, burst, stand */
    s32 level;                          /* 0x38: how often the player has pushed on */
    s32 updatesToHit;                   /* 0x3C: counts down to the hit of the first burst */
    bool falls;                         /* 0x40: the player is in the air */
    EffectHandle charging;              /* 0x42 */
    s64 serial;                         /* 0x48: number of the hits of this burst */
    EmptySphere spot;                   /* 0x50: where the last enemy was hit */
    SparkCamera camera;                 /* 0x70 */

    HeroSpark(HeroCostume *owner);
    virtual ~HeroSpark();
    virtual PlayerState *update() { return (this->*step)(); }

    PlayerState *begin();
    PlayerState *waitForCharge();
    PlayerState *burst();
    PlayerState *stand();
    void flash(u8 first);
    void strike(s32 strength, bool hits);
    void strikeOne(PlayerBody *player, Target *target, bool hits);
};                                  /* 0x80 */

/* Dashes to a monkey, catches it and jumps off to the next one. */
struct HeroCatch : CatchAction {
    HeroCostume *costume;           /* 0x194 */
    s32 caught;                     /* 0x198: how many so far */
    bool holds;                     /* 0x19C: the player has reached this one */
    bool dashes;                    /* 0x19D: the dash of beginApproach still goes on */
    bool landing;                   /* 0x19E: in the failure: the sound of the landing is still to come */
    s32 updatesToJump;              /* 0x1A0: how long the player stays with this one */
    f32 reachTime;                  /* 0x1A4: seconds since the dash began */
    EffectNumber trail;             /* 0x1A8 */
    s32 updatesLeft;                /* 0x1AC: of the strike; in the success: until the player lands */
    s32 updatesToStrike;            /* 0x1B0 */
    Vector side;                    /* 0x1C0: to one side of the player */

    HeroCatch(HeroCostume *owner);
    virtual ~HeroCatch();
    virtual void beginApproach();
    virtual s32 updateApproach();
    virtual void beginStrike();
    virtual s32 updateStrike();
    virtual void beginSuccess();
    virtual void updateSuccess(s32 stage, f32 left);
    virtual void aimSuccess(FollowCamera *camera);
    virtual void beginRelease();
    virtual PlayerState *updateRelease();
    virtual void aimRelease(FollowCamera *camera);
    virtual void beginFailure();
    virtual PlayerState *updateFailure();
};                                  /* 0x1D0 */

/* How far the lightning reaches, by its strength 0 to 2: 30 units each time. The second number (6, 12, 20) is never used; it was
 * meant as the power, probably.
 * matching device: the view as integers keeps the copy of the table ahead of the other stores in HeroSpark::strike. */
union SparkReach {
    struct { f32 range, unknown_04; } level[3];
    s32 words[6];
};
extern const SparkReach sparkReach;     /* hero/spark_reach.cpp */

extern "C" {
void Hero_raiseWave(u128 from, u128 to, u128 direction, f32 size);
BulletEntity_hro_laser *BulletEntity_hro_laser_create(HeroCostume *costume, AimList *targets, u128 position, u128 way,
                                                      s32 most, s32 count);
PlayerState *HeroDash_create(HeroCostume *costume, const DashStyle &style, u128 from, u128 direction, EffectNumber *trail);
PlayerState *HeroAirDash_create(HeroCostume *costume, const DashStyle &style, u8 rolls);
PlayerState *HeroAirDash_createLong(HeroCostume *costume, s32 rolls);
PlayerState *HeroShootLaser_create(HeroCostume *costume, u128 from, bool afterDash);
PlayerState *HeroSpark_create(HeroCostume *costume);
PlayerState *HeroCatch_create(HeroCostume *costume);
CostumeAction *HeroCostume_create(PlayerBody *player);
}

#endif
