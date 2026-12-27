#ifndef GAME_GADGETS_FLYER_H
#define GAME_GADGETS_FLYER_H

/*
 * The Sky Flyer: the propeller in the hand (Flyer) and the flight with it (FlyerAction). The player moves the right stick to and
 * fro or round and round, and the propeller lifts the player to a fixed height above the take-off (FlyerRising). From there the
 * player sinks slowly (FlyerFalling) for as long as the stick is kept turning. While rising, the propeller hits what it touches.
 *
 * A turn of the stick (rightTurns counts them): it points to the other side than at the last turn. The turns are forgotten when
 * the next one does not come within half a second, even if the stick is held.
 *
 * The names FlyerAction, FlyerRising and FlyerFalling are the original ones. docs/game/gadgets/flyer.md describes the flight.
 */

#include "game/gadgets/camera.h"
#include "random_range.h"

/* From where the flight began: the value of PlayerBody::air at that moment (any PlayerAir, not only these), or AIR_FLYER if the
 * flight cannot rise any more. It decides where the rise is slowed down and how fast the player can move while falling. */
enum FlyerStart {
    START_ON_GROUND = 0,
    START_IN_JUMP = 2,
    START_IN_SECOND_JUMP = 3 /* also given by another state that uses FlyerRising and FlyerFalling: the glide with a cloth
                              * (0x005964B8) */
};

/* The flyer in the player's hand. */
struct Flyer : Gadget {
    u128 position;                  /* 0x80: of the propeller in the world */
    f32 angle;                      /* 0x90: of the propeller, 0 to 360 degrees, in radians */
    f32 turn;                       /* 0x94: how far it turns per frame */
    f32 wantedSize;                 /* 0x98: size to which the propeller grows or shrinks */
    f32 size;                       /* 0x9C: 1 while flying, 0.2 when nothing goes on */
    u128 direction;                 /* 0xA0: the first axis of the propeller in the world, for the effect */
    Vector effectSize;              /* 0xB0 */
    EffectHandle effect;            /* 0xC0: "fx_pl_com_Flyer1" */
    bool spins;                     /* 0xC4: a state of the player wants it to turn in this frame */

    inline Flyer(PlayerBody *owner) NOT_INLINED;
    inline virtual ~Flyer();
    virtual void onSelect();
    virtual void onDeselect();
    virtual void attach();
    virtual void onUpdate();
    inline virtual void setModelVisible(bool visible);
};                                  /* 0xD0 */

extern "C" {
extern Flyer *theFlyer;             /* the flyer, or 0 */
extern f32 flyerFastestTurn;        /* 30 degrees per frame */
}

/* What the propeller hits in one frame. */
struct FlyerHit : GadgetHit {
    PlayerBody *owner;              /* 0x60 */

    FlyerHit(PlayerBody *player, s64 serial, f32 damage, HitSphere *sphere)
        : GadgetHit(player, serial, damage, 0, sphere, sphere), owner(player)
    {
    }
};                                  /* 0x70 */

/*
 * The state of the player for the whole flight, from the first turn of the stick. Its phases:
 *
 *   beginWindUp, windUp    on the ground: the player spins the propeller; the 4th turn of the stick lifts off
 *   beginRise, rise        the inner state is a FlyerRising
 *   beginFall, fall        the inner state is a FlyerFalling
 *
 * In the air the flight begins with beginRise, or with beginFall if the flyer has been used since the player left the ground or
 * the player has fallen more than 3 units below the take-off.
 */
struct FlyerAction : PlayerState {
    PlayerState *(FlyerAction::*phase)(); /* 0x2C */
    s32 start;                      /* 0x34: FlyerStart */
    s32 turns;                      /* 0x38: greatest number of turns of the stick so far */
    s32 idleUpdates;                /* 0x3C: during windUp: since the last turn */
    s32 updatesToRise;              /* 0x40: counts down; at 0 the player is lifted */
    f32 damage;                     /* 0x44: from gmechaconfig.exdb */
    HitSphere propeller;            /* 0x50: what it hits: around a point 20 units above the player's place */
    s32 updatesToEffect;            /* 0x70: counts down to the next effect at the propeller */
    s32 updatesToWind;              /* 0x74: counts down to the next effect on the ground */
    s64 serial;                     /* 0x78: of the hits: the flight counts as one swing */

    inline FlyerAction(PlayerBody *player) NOT_INLINED;
    inline virtual ~FlyerAction();
    inline virtual PlayerState *update();

    inline PlayerState *begin();
    inline PlayerState *beginWindUp();
    inline PlayerState *windUp();
    inline PlayerState *beginRise();
    inline PlayerState *rise();
    inline PlayerState *beginFall();
    inline PlayerState *fall();
    inline PlayerState *fly() NOT_INLINED;
    inline void spin(f32 size) NOT_INLINED;
    inline void blowWind();
};                                  /* 0x80 */

struct FlyerRising;
struct FlyerFalling;

/* Moves the camera away while the player rises. */
struct FlyerRisingCamera : CameraHook {
    FlyerRising *rising;            /* 0x0C */

    FlyerRisingCamera() : CameraHook(300) {}
    inline virtual ~FlyerRisingCamera();
    inline virtual void aim(FollowCamera *camera);
};

/* Lifts the player to the greatest height of the flyer. It returns when that is reached or there is a ceiling. */
struct FlyerRising : PlayerState {
    PlayerState *(FlyerRising::*phase)(); /* 0x2C */
    s32 start;                      /* 0x34: FlyerStart */
    f32 speed;                      /* 0x38: upwards, units per second */
    FlyerRisingCamera camera;       /* 0x3C */

    inline FlyerRising(PlayerBody *player, s32 from);
    inline virtual ~FlyerRising();
    inline virtual PlayerState *update();
    inline PlayerState *begin();
    inline PlayerState *rise();
};                                  /* 0x50 */

/* Lets the camera look down on the player who falls. */
struct FlyerFallingCamera : CameraHook {
    FlyerFalling *falling;          /* 0x0C */

    FlyerFallingCamera() : CameraHook(300) {}
    inline virtual ~FlyerFallingCamera();
    inline virtual void aim(FollowCamera *camera);
};

/* Lets the player sink. It never ends by itself: FlyerAction does that. */
struct FlyerFalling : PlayerState {
    PlayerState *(FlyerFalling::*phase)(); /* 0x2C */
    s32 start;                      /* 0x34: FlyerStart */
    f32 time;                       /* 0x38: seconds since the fall began */
    bool looksDown;                 /* 0x3C: the camera has begun to rise; it does not come down again */
    FlyerFallingCamera camera;      /* 0x40 */

    inline FlyerFalling(PlayerBody *player, s32 from);
    inline virtual ~FlyerFalling();
    inline virtual PlayerState *update();
    inline PlayerState *begin();
    inline PlayerState *fall();
};                                  /* 0x50 */

extern "C" {
Flyer *Flyer_create(PlayerBody *player);
PlayerState *flyer_createAction(const PlayerState *state);
FlyerRising *FlyerRising_create(PlayerBody *player, s32 start);
FlyerFalling *FlyerFalling_create(PlayerBody *player, s32 start);
void flyer_stayInRange(PlayerBody *player);
void flyer_initializeVariables(s32 initialize, s32 priority);
void flyer_initialize();
}

/* The rest of this file is the functions that the original had inside the classes. */

/* ---- Flyer ---- */

inline Flyer::Flyer(PlayerBody *owner) : Gadget(gadget_getModelName("fly"), owner, GADGET_FLYER), spins(false)
{
    theFlyer = this;
}

inline Flyer::~Flyer()
{
    theFlyer = 0;
}

/* Shows or hides the model; called through the table when the gadget appears or disappears. */
inline void Flyer::setModelVisible(bool visible)
{
    ModelNode_setShown(model, visible);
}

/* ---- FlyerAction ---- */

static const Name16 FLYER_ACTION = {"FlyerAction"};

inline FlyerAction::FlyerAction(PlayerBody *player)
    : PlayerState(FLYER_ACTION.name, player), phase(&FlyerAction::begin), turns(0), idleUpdates(0), updatesToRise(0)
{
    /* matching device: the settings go through a variable of their own. */
    PlayerSettings *settings = playerSettings;
    damage = PlayerSettings_findMachine(settings, "fly")->damage1;
    propeller.center = 0;
    propeller.radius = 0.0f;
    updatesToEffect = updatesOf(1.4999989f);
    updatesToWind = updatesOf(10.499998f);
    serial = newSerial();
}

/* The end of the flight: silence, no effect, and nothing is hit any more. */
inline FlyerAction::~FlyerAction()
{
    PlayerEffects_stopLoop(&body->effects, 0);
    EffectHandle_stop(&theFlyer->effect, 0);
    HitList_deleteAll(D_00697CF8);
}

/* Called every frame (PlayerState_updateAll) after the inner state, if there is one; so are the two other update functions
 * here. */
inline PlayerState *FlyerAction::update()
{
    return (this->*phase)();
}

/* A point so many units above another one. */
static inline Vector pointAbove(u128 place, f32 distance)
{
    s128 up = simd_Vector_make(0.0f, distance, 0.0f, 0.0f);
    return add((Vector)place, (Vector)up);
}

/* A point so many units above the player's place. */
static inline Vector pointAbovePlayer(const PlayerBody *player, f32 distance)
{
    return pointAbove(Vector_withHeight(player->mover.position.flat.value, player->mover.position.height.value), distance);
}

/* Decides how the flight begins: on the ground, in the air when it cannot rise any more (see above), or in the air. */
inline PlayerState *FlyerAction::begin()
{
    PlayerBody *player = this->body;
    player->stateFlags = STATE_NO_GADGET;
    player->action = ACTION_PERFORM;
    PlayerBody_closeGadgetSelect(player);
    player->lookParts = 1;
    player->stepPhase = SIDE_0;
    s32 cannotRise = PlayerBody_isBelowTakeOff(player);
    f32 speed;
    if (!PlayerBody_isInAir(player)) {
        speed = 0.0f;
        start = START_ON_GROUND;
        s32 air = player->air;
        updatesToRise = updatesOf(12.499998f);
        if (air == AIR_TAKE_OFF)
            player->air = AIR_NONE;
        phase = &FlyerAction::beginWindUp;
    } else if (cannotRise) {
        speed = 0.0f;
        start = AIR_FLYER;
        PlayerBody *owner = this->body;
        /* matching device: the height is read before the effects; else this would be pointAbovePlayer. */
        f32 height = owner->mover.position.height.value;
        PlayerEffects *voice = &owner->effects;
        Vector place = pointAbove(Vector_withHeight(owner->mover.position.flat.value, height), 25.0f);
        PlayerEffects_startLoopAt(voice, "Mech_Tobitonbo_Spin_fuyu", (u128)place, 0);
        PlayerEffects_playSound(voice, "COM3_Split_Lost");
        PlainMotionClip motion;
        playerMotion_makeWhole(&motion, "fly_s_fly");
        MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 4, 1.0f);
        phase = &FlyerAction::beginFall;
    } else {
        speed = -24.0f;
        /* matching device: read as the enum, which the compiler keeps apart from the other whole numbers. */
        start = *(const PlayerAir *)&player->air;
        updatesToRise = updatesOf(9.499998f);
        phase = &FlyerAction::beginRise;
    }
    player->setRiseSpeed(speed);
    return PlayerState_updateAll(this);
}

/* The player stops and starts to turn the propeller. */
inline PlayerState *FlyerAction::beginWindUp()
{
    PlayerBody *player = this->body;
    PlayerBody_startSlide(player, -156.0f);
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, "fly_s_start");
    MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, 6, 1.0f);
    PlayerBody *owner = this->body;
    PlayerEffects_startLoopAt(&owner->effects, "Mech_Tobitonbo_LeftHand_Spin", ((Matrix *)&owner->joints[JOINT_RIGHT_HAND])->row[3], 0);
    phase = &FlyerAction::windUp;
    return PlayerState_updateAll(this);
}

/* The player stands and turns the propeller: the longer the last turn of the stick is over, the slower. The 4th turn lifts off.
 * With the stick let go the player may walk, jump or lie down, and simply stands again when the turns are forgotten. */
inline PlayerState *FlyerAction::windUp()
{
    PlayerBody *player = this->body;
    s32 now = rightTurns(player->sticks);
    if (turns < now) {
        turns = now;
        idleUpdates = 0;
    } else {
        ++idleUpdates;
    }
    if (PlayerBody_getRightLength(player) == 0.0f || player->costume->gadget != GADGET_FLYER) {
        StateRequest allowed;
        allowed.flags = rightTurns(player->sticks) ? REQUEST_MOVE | REQUEST_JUMP | REQUEST_LIE
                                           : REQUEST_REST | REQUEST_MOVE | REQUEST_JUMP | REQUEST_LIE;
        allowed.frame = -1.0f;
        allowed.blendFrames = 10;
        PlayerState *next = playerState_createFromInput(player, allowed);
        if (next) {
            PlayerBody_startSlide(player, 0.0f);
            return next;
        }
    } else if (rightTurns(player->sticks) >= 4) {
        PlayerBody_leaveGround(player, AIR_FLYER);
        PlayerEffects_raiseDust(&player->effects, 4);
        phase = &FlyerAction::beginRise;
        return PlayerState_updateAll(this);
    }
    f32 slower = idleUpdates * 0.3f;
    f32 slowest = 0.4f;
    f32 rate = greater(2.0f - slower, slowest);
    playedMotion(player)->speed = rate;
    spin(0.3f);
    return 0;
}

/* The propeller lifts the player off: gravity ends, and the motion and the sound of the flight start. */
inline PlayerState *FlyerAction::beginRise()
{
    PlayerBody *player = this->body;
    player->action = ACTION_FLY;
    player->stateFlags |= STATE_NO_FALL;
    PlainMotionClip start, fly;
    playerMotion_makeWhole(&start, "fly_s_start2");
    playerMotion_makeWhole(&fly, "fly_s_fly");
    MotionPlayer *motions = MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &start, 4, 1.0f);
    motions->newest->tracks[0].once = 1;
    MotionPlayer_queueMotion(motions, &fly, 0, 1.0f);
    PlayerBody *owner = this->body;
    PlayerEffects *voice = &owner->effects;
    Vector place = pointAbovePlayer(owner, 25.0f);
    PlayerEffects_startLoopAt(voice, "Mech_Tobitonbo_Spin_fuyu", (u128)place, 0);
    PlayerEffects_playSound(voice, "COM3_Split_Lost");
    phase = &FlyerAction::rise;
    return PlayerState_updateAll(this);
}

/* The player floats up with 12 units per second for the time in updatesToRise; then a FlyerRising takes over. When that is over
 * the player falls. The propeller hits everything within 6 units around a point 20 units above the player's place. */
inline PlayerState *FlyerAction::rise()
{
    f32 size = 1.0f;
    PlayerBody *player = this->body;
    if (--updatesToRise == 0) {
        PlayerState_setInner(this, FlyerRising_create(player, start));
    } else if (updatesToRise > 0) {
        player->setRiseSpeed(12.0f);
        size = 0.4f;
    } else if (innerChanged) {
        phase = &FlyerAction::beginFall;
        PlayerState *next = PlayerState_updateAll(this);
        /* matching device: keeps this an ordinary call; the other one below as well. */
        asm("");
        return next;
    }
    spin(size);
    PlayerBody *owner = this->body;
    HitSphere *sphere = &propeller;
    Vector center = pointAbovePlayer(owner, 20.0f);
    sphere->center = (u128)center;
    propeller.radius = 6.0f;
    FlyerHit *hit = new FlyerHit(owner, serial, damage, sphere);
    HitList *hits = D_00697CF8;
    HitList_add(hits, hit);
    PlayerState *next = fly();
    asm("" : "+r"(next));
    return next;
}

/* From here on a FlyerFalling moves the player. */
inline PlayerState *FlyerAction::beginFall()
{
    PlayerBody *player = this->body;
    s32 from = start;
    player->stateFlags |= STATE_NO_FALL;
    PlayerState_setInner(this, FlyerFalling_create(player, from));
    phase = &FlyerAction::fall;
    return PlayerState_updateAll(this);
}

/* The flight goes on until fly ends it or the player takes hold of something. Nothing is hit any more. */
inline PlayerState *FlyerAction::fall()
{
    PlayerBody *player = this->body;
    spin(1.0f);
    PlayerState *next = playerState_createHolding(player);
    if (next)
        return next;
    return fly();
}

/* While the player is less than 60 units above the ground, wind from the flyer is seen there about once per second, the stronger
 * the nearer. */
inline void FlyerAction::blowWind()
{
    PlayerBody *player = this->body;
    f32 distance = player->ground.distance;
    if (distance < 60.0f) {
        if (--updatesToWind == 0) {
            f32 size = 60.0f - distance;
            size *= Random_float(&gameRandom, 0.07f, 0.12f);
            size = greater(size, 2.0f);
            size = lesser(size, 4.0f);
            PlayerEffects_blowWind(&player->effects, size);
            updatesToWind = updatesOf(54.499996f);
        }
    }
}

/* What rising and falling have in common: the player leans up to 16 degrees into curves, and the flight ends when the player no
 * longer turns the stick, puts the flyer away or asks for a drop. */
inline PlayerState *FlyerAction::fly()
{
    PlayerBody *player = this->body;
    PlayerBody_lean(player, 0.27925265f, 1.0f, 24.0f, 0.5f);
    if (PlayerBody_wantsHipDrop(player))
        return PlayerHipDrop_create(player);
    if (rightTurns(player->sticks) == 0 || player->costume->gadget != GADGET_FLYER) {
        f32 speed = player->mover.velocity.height.value;
        if (speed >= 0.0f)
            speed *= 0.5f;
        return PlayerFall_create(player, 1, 0.5f, speed);
    }
    blowWind();
    return 0;
}

/* Tells the flyer to spin in this frame, with the propeller at this size, and starts its effect anew every 30 frames. More than
 * 30 units above the ground the controller shakes as well. */
inline void FlyerAction::spin(f32 size)
{
    PlayerBody *player = this->body;
    if (--updatesToEffect == 0) {
        updatesToEffect = updatesOf(30.499998f);
        Flyer *flyer = theFlyer;
        const u128 *place = &flyer->position;
        EffectHandle_remove(&flyer->effect);
        /* matching device: not an EffectHandle, because that would be set to -1 first. */
        struct { s16 index, serial; } effect;
        simd::Octaword name = Octaword_fromText("fx_pl_com_Flyer1");
        effects_playAt((EffectHandle *)&effect, &name, *place);
        flyer->effect = *(EffectHandle *)&effect;
        EffectAnchor *anchor = EffectHandle_following(&flyer->effect);
        anchor->unknown_04 = 0;
        anchor->frames = -1;
        EffectHandle_following(&flyer->effect)->position = place;
        EffectHandle_following(&flyer->effect)->direction = &flyer->direction;
        EffectHandle_following(&flyer->effect)->size = (const u128 *)&flyer->effectSize;
        if (player->ground.distance > 30.0f)
            PlayerEffects_vibrate(&player->effects, 8, 0.8f);
    }
    theFlyer->wantedSize = size;
    theFlyer->spins = rightTurns(player->sticks) > 0;
}

/* ---- FlyerRising ---- */

static const Name16 FLYER_RISING = {"FlyerRising"};

inline FlyerRising::FlyerRising(PlayerBody *player, s32 from)
    : PlayerState(FLYER_RISING.name, player), phase(&FlyerRising::begin), start(from)
{
    camera.rising = this;
}

inline FlyerRisingCamera::~FlyerRisingCamera() {}

inline FlyerRising::~FlyerRising() {}

inline PlayerState *FlyerRising::update()
{
    return (this->*phase)();
}

/* Sets the first speed upwards. From here on PlayerBody::gliding says that the flyer has been used. */
inline PlayerState *FlyerRising::begin()
{
    PlayerBody *player = this->body;
    player->action = ACTION_FLY;
    player->air = AIR_FLYER;
    player->stateFlags |= STATE_NO_FALL;
    player->gliding = true;
    PlayerFace_setMood(&player->face, 0);
    speed = playerSettings->flyerPower;
    phase = &FlyerRising::rise;
    return PlayerState_updateAll(this);
}

static inline bool isAbove(const u128 &place, f32 height) { return height < getY((Vector)place); }

/* Gets faster until the player is near the greatest height (52 units above the take-off), then slower. Over when the player has
 * nearly stopped or has struck a ceiling. */
inline PlayerState *FlyerRising::rise()
{
    PlayerBody *player = this->body;
    f32 highest = getY(player->takeOffPosition) + playerSettings->flyerHeight;
    u128 place = placeOf(player);
    if (isAbove(place, highest)) {
        setPlace(player, withY(placeOf(player), highest));
        player->setRiseSpeed(0.0f);
    }
    f32 brakeDistance;
    switch (start) {
    case START_IN_JUMP: brakeDistance = 10.0f; break;
    case START_IN_SECOND_JUMP: brakeDistance = 6.0f; break;
    default: brakeDistance = 11.0f; break;
    }
    bool over = false;
    if (player->groundEvents & GROUND_CEILING) {
        speed = 0.0f;
        over = true;
    } else if (highest - brakeDistance < player->mover.position.height.value) {
        PlayerBody_slowDown(player, 0.5f);
        player->setRiseSpeed(0.0f);
        speed *= 0.82f;
        if (speed < playerSettings->flyerFallGravity)
            over = true;
    } else {
        speed -= playerSettings->flyerRiseGravity;
    }
    player->setRiseSpeed(speed);
    PlayerState *next;
    if (over) {
        next = PlayerDummy_create();
    } else {
        if (PlayerBody_hasInput(player, INPUT_MOVE))
            PlayerBody_accelerate(player, playerSettings->flyerRiseAccel, playerSettings->flyerRiseSpeed);
        else
            PlayerBody_slowDown(player, 0.96f);
        flyer_stayInRange(player);
        next = 0;
    }
    return next;
}

/* Puts the camera 40 units away and 20 units up. */
inline void FlyerRisingCamera::aim(FollowCamera *camera)
{
    f32 still = 0.0f;
    camera->settings.lookRate = still;
    camera->settings.lookRate2 = 0.03f;
    camera->settings.heightRate = still;
    camera->settings.heightRate2 = 0.03f;
    camera->settings.flags &= ~CAMERA_FLAG_40;
    camera->settings.distanceRate = 0.5f;
    camera->settings.lookHeight = 4.0f;
    camera->settings.height = 20.0f;
    camera->settings.distance = 40.0f;
}

/* ---- FlyerFalling ---- */

static const Name16 FLYER_FALLING = {"FlyerFalling"};

inline FlyerFalling::FlyerFalling(PlayerBody *player, s32 from)
    : PlayerState(FLYER_FALLING.name, player), phase(&FlyerFalling::begin), start(from), time(0.0f), looksDown(false)
{
    camera.falling = this;
}

inline FlyerFallingCamera::~FlyerFallingCamera() {}

inline FlyerFalling::~FlyerFalling() {}

inline PlayerState *FlyerFalling::update()
{
    return (this->*phase)();
}

/* The player keeps the speed upwards that is left from the rise. */
inline PlayerState *FlyerFalling::begin()
{
    PlayerBody *player = this->body;
    player->action = ACTION_FLY;
    player->stateFlags |= STATE_NO_FALL;
    player->gliding = true;
    PlayerFace_setMood(&player->face, 0);
    phase = &FlyerFalling::fall;
    return PlayerState_updateAll(this);
}

/* The player sinks with at most 24 units per second. How fast the left stick can move the player depends on the start. */
inline PlayerState *FlyerFalling::fall()
{
    PlayerBody *player = this->body;
    f32 speed = limited(player->mover.velocity.height.value - playerSettings->flyerFallGravity, 24.0f);
    player->setRiseSpeed(speed);
    if (PlayerBody_hasInput(player, INPUT_MOVE)) {
        f32 fastest;
        if (start == START_ON_GROUND)
            fastest = playerSettings->flyerFallSpeed;
        else if (start == START_IN_JUMP)
            fastest = playerSettings->flyerFallSpeed1;
        else
            fastest = playerSettings->flyerFallSpeed2;
        PlayerBody_accelerate(player, playerSettings->flyerFallAccel, fastest);
    } else {
        PlayerBody_slowDown(player, 0.96f);
    }
    time += game_pictureTime;
    flyer_stayInRange(player);
    return 0;
}

/* As soon as the ground is 35 units below the player, the camera goes up and looks down. Its height is 100 units for each second
 * since the fall began, 50 at most, also when it begins later. */
inline void FlyerFallingCamera::aim(FollowCamera *camera)
{
    FlyerFalling *falling = this->falling;
    camera->settings.flags &= ~CAMERA_FLAG_40;
    if (falling->looksDown || falling->body->ground.distance >= 35.0f) {
        f32 still = 0.0f;
        f32 height = lesser(falling->time * 100.0f, 50.0f);
        camera->settings.lookRate = still;
        camera->settings.heightRate = still;
        camera->settings.height = height;
        falling->looksDown = true;
        camera->settings.lookHeight = height * -0.2f;
        camera->settings.distance = 40.0f;
        camera->settings.distanceRate = 0.5f;
        camera->settings.lookRate2 = 30.0f;
        camera->settings.heightRate2 = 20.0f;
    }
}

#endif
