#ifndef GAME_GADGETS_HOOP_H
#define GAME_GADGETS_HOOP_H

/*
 * The Dash Hoop: the ring around the player's waist (Hoop) and what the player does with it. Turning the right stick makes the
 * hoop spin (HoopCharge). After four quarter turns it is full, and the player can run very fast with the left stick (HoopDash)
 * for 2.5 seconds. Who is touched by the runner is hit.
 *
 * The names HoopCharge and HoopDash are the original ones. docs/game/gadgets/hoop.md describes the course of a dash.
 */

#include "game/gadgets/camera.h"
#include "random_range.h"

extern "C" const f32 hoopChargeLevels[1];   /* 4 quarter turns */

/*
 * Measures how far the player has got with turning the right stick. progress grows with every quarter turn, or with the time for
 * as long as the stick is turned; if the stick is not turned for idleLimit seconds, all starts again. StickCounter_getLevel tells
 * which level has been reached. The weapons of some costumes have one as well. The name is ours.
 *
 * A quarter turn: the stick points more than 90 degrees away from where it pointed at the last one (Stick_updateTurns). Pushing it
 * straight to the other side within one frame does not count.
 */
struct StickMeter {
    f32 progress;                   /* 0x04: quarter turns or seconds, see countsTurns */
    s32 levelCount;                 /* 0x08 */
    const f32 *levels;              /* 0x0C: how much progress each level takes */
    f32 restTime;                   /* 0x10: seconds since the stick was let go; nobody here reads it */
    s32 turns;                      /* 0x14: quarter turns, one after the other */
    f32 idleTime;                   /* 0x18: seconds since the last quarter turn */
    f32 idleLimit;                  /* 0x1C */
    s32 countsTurns;                /* 0x20: 1: progress is turns, 0: seconds */
    u128 lastDirection;             /* 0x30: where the stick pointed to in the last frame */

    /* The owner sets the fields (Hoop::setLevels). The argument is not used. */
    StickMeter(s32) {}
    virtual void update();          /* 0x00: once per frame */
    virtual void reset();           /* 0x04: sets turns and restTime to 0 */

    /* matching device: a method makes the compiler call reset by the table of virtual functions, as in the original. */
    void callReset() { reset(); }
};                                  /* 0x40 */

/* How the hoop moves around the waist: a full one turns fast, an empty one slower and slower, and it tilts like a spring when
 * the player moves up or down. */
struct HoopSway {
    f32 angle;                      /* radians */
    f32 turn;                       /* radians per frame; loses a tenth in every frame */
    f32 tilt;                       /* 1 is 30 degrees */
    f32 tiltSpeed;                  /* per second */
    f32 height, lastHeight;         /* of the player's waist in this frame and the one before */
};

/* An effect at the hoop. */
struct HoopGlow : EffectHandle {
    /* matching device: the argument is not used; it lets the constructor of Hoop do something in front of this member. */
    HoopGlow(s32) {}
};

/* The hoop. It is full (updatesLeft > 0) or empty; HoopDash is only possible while it is full. Times are numbers of updates. */
struct Hoop : Gadget {
    s32 fullUpdates;                /* 0x80: how long a full hoop lasts (PlayerSettings::hoopTime) */
    s32 updatesLeft;                /* 0x84 */
    s32 extraUpdates;               /* 0x88: this is used up first as long as the player goes on turning the stick */
    s32 pauseUpdates;               /* 0x8C: the hoop has just run empty; it cannot be filled again before this is over */
    f32 bobAngle;                   /* 0x90: an empty hoop floats up and down: 72 frames for once */
    u128 offset;                    /* 0xA0: from the waist: 3 units to where the right stick points, and the floating */
    f32 unknown_B0;                 /* only set to 0 */
    StickMeter stick;               /* 0xC0: one level: 4 quarter turns (hoopChargeLevels) */
    HoopGlow glow;                  /* 0x100: "fx_pl_com_hoop0": as long as the hoop is visible */
    EffectHandle readyGlow;         /* 0x104: "fx_pl_com_hoop2": as long as it is full */
    u8 unknown_108[0x18];
    HoopSway sway;                  /* 0x120 */

    inline Hoop(PlayerBody *owner) NOT_INLINED;
    inline virtual ~Hoop();
    virtual void onSelect();
    virtual void onDeselect();
    virtual void attach();
    virtual void onUpdate();
    inline virtual void setModelVisible(bool visible);

    /* matching device: the constructor uses these two for stick, because the compiler has to see its fields as offsets from the
     * hoop. The first one runs before the constructor of StickMeter, the second one after it. */
    s32 setLevels()
    {
        stick.levelCount = 1;
        stick.levels = hoopChargeLevels;
        stick.turns = 0;
        return 0;
    }

    s32 setUpStick()
    {
        stick.progress = 0.0f;
        stick.restTime = 0.0f;
        stick.idleTime = 0.0f;
        stick.idleLimit = 0.333333f;
        stick.countsTurns = 1;
        stick.lastDirection = 0;
        return 0;
    }

    void updateSway();              /* with onUpdate in hoop/Hoop_onUpdate.cpp */
    inline void stop();
    inline void fill();
    inline bool isReady();
    /* How full the hoop is, 0 to 1. */
    f32 fullness() const { return (f32)updatesLeft / (f32)fullUpdates; }
};                                  /* 0x140 */

/*
 * The player stands and spins the empty hoop: the motion "hop_w_roll" is not played but set to the place that fits the
 * direction of the right stick. Ends 20 frames after the stick was let go, or when the player walks.
 */
struct HoopCharge : PlayerState {
    PlayerState *(HoopCharge::*phase)(); /* 0x2C */
    f32 idleTime;                   /* 0x34: seconds since the stick was let go */
    f32 lastTime;                   /* 0x38: time of the motion in the last frame, -1 when the stick was let go */
    Vector direction;               /* 0x40: of the stick as seen from the player */
    Vector smoothDirection;         /* 0x50: goes there half of the way in each frame */

    HoopCharge(PlayerBody *player);
    inline virtual ~HoopCharge();
    inline virtual PlayerState *update();
    inline PlayerState *begin();
    inline PlayerState *charge();
};                                  /* 0x60 */

/* What the player hits while running, in one frame and at one of three places. */
struct HoopHit : GadgetHit {
    HoopHit(PlayerBody *player, s64 serial, f32 power, HitSphere *place) : GadgetHit(player, serial, power, 0, place, place) {}
    inline virtual void onHit(s32 result);
};                                  /* 0x60 */

struct HoopDash;

/* Rolls the picture a little when the player runs into a curve. */
struct HoopDashCamera : CameraHook {
    HoopDash *dash;                 /* 0x0C */

    HoopDashCamera() : CameraHook(101) {}
    inline virtual ~HoopDashCamera();
    inline virtual void aim(FollowCamera *camera);
};

/* One of the places where the runner hits. */
struct HoopHitPlace : HitSphere {
    HoopHitPlace()
    {
        center = 0;
        radius = 0.0f;
    }
};

enum { HOOP_HIT_PLACES = 3 };       /* 120 degrees from each other */

/*
 * The hoop is full. The player stands (beginWait, wait) until the left stick is pushed, and runs then (beginRun, run) until the
 * hoop is empty or something else is asked for. The hoop is empty after this state.
 */
struct HoopDash : PlayerState {
    PlayerState *(HoopDash::*phase)(); /* 0x2C */
    s32 unknown_34;                 /* only set to 0 */
    f32 angle;                      /* 0x38: of the first place in hits around the player, radians */
    s32 updatesToSerial;            /* 0x3C: counts down from 8; at 0 the same enemy can be hit again */
    s64 serial;                     /* 0x40: of the hits */
    HoopHitPlace hits[HOOP_HIT_PLACES]; /* 0x50 */
    s32 updatesToSpeed;             /* 0xB0: counts down; at 0 the player gets fast */
    s32 updatesToDust;              /* 0xB4: counts down to the next dust from the ground */
    f32 cameraRoll;                 /* 0xB8: radians */
    HoopDashCamera camera;          /* 0xBC */

    inline HoopDash(PlayerBody *player) NOT_INLINED;
    inline virtual ~HoopDash();
    inline virtual PlayerState *update();
    PlayerState *begin();           /* these five are in hoop.cpp, begin and beginRun in hoop/run/HoopDash_begin.cpp */
    PlayerState *beginWait();
    PlayerState *wait();
    PlayerState *beginRun();
    PlayerState *run();
    inline void hit() NOT_INLINED;
    inline void refill() NOT_INLINED;
};                                  /* 0xD0 */

extern "C" {
extern Hoop *theHoop;               /* the hoop, or 0 */

extern s32 hoopReadySound;          /* number of the sound that plays while the hoop is full and the player stands; 0: none */
extern s32 hoopDashSound;           /* and while the player runs */

Hoop *Hoop_create(PlayerBody *player);
PlayerState *hoop_createAction(const PlayerState *state);
void hoop_startReadySound(const simd::Octaword *sound);
void hoop_stopReadySound();
void hoop_startDashSound(const simd::Octaword *sound);
void hoop_stopDashSound();
f32 hoop_getAngle(f32 x, f32 y);
void hoop_initializeVariables(s32 initialize, s32 priority);
void hoop_initialize();

/* Other areas */
s32 StickCounter_getLevel(const StickMeter *);              /* the highest level that is reached, -1 for none */
s32 sound_play(const simd::Octaword *sound);     /* starts a sound without a place, returns its number */
s32 SHandle_isAlive(s32 number);                      /* the sound with this number still plays; only the low byte counts */
void *SHandle_h2p(s32 number);                    /* the sound with this number */
s32 SHandle_none();                                /* the number of no sound: 0 */
void SoundEffect_stop(void *sound, s32 how);           /* stops a sound; the two values of how are not understood */
void EffectHandle_setDepthShift(EffectNumber *, f32 value);      /* a value of the effect at 0xA4, the hoop sets 0.5; probably its size */
Matrix *Matrix_invert(Matrix *out, const Matrix *m);        /* the inverse of a matrix */
}

/* The rest of this file is the functions that the original had inside the classes. */

/* ---- Hoop ---- */

/* Starts a motion of the player that blends into it from the one that plays. */
static inline MotionPlayer *startMotion(PlayerBody *player, const char *name, s32 blendFrames, f32 rate)
{
    PlainMotionClip motion;
    playerMotion_makeWhole(&motion, name);
    return MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(player), &motion, blendFrames, rate);
}

/* What is left of a number after taking the divisor out as often as possible. */
static inline f32 remainder(f32 number, f32 divisor) { return number - wholePart(number / divisor) * divisor; }

/* The address of a name that only exists until the end of the statement. */
static inline const simd::Octaword *addressOf(const simd::Octaword &name) { return &name; }

inline Hoop::Hoop(PlayerBody *owner)
    : Gadget(gadget_getModelName("hop"), owner, GADGET_HOOP), stick(setLevels()), glow(setUpStick())
{
    theHoop = this;
    fullUpdates = (s32)(playerSettings->hoopTime * game_pictureRate);
}

/* Makes the hoop empty and ends its sounds, its glow and all hits. */
inline void Hoop::stop()
{
    updatesLeft = 0;
    extraUpdates = 0;
    stick.progress = 0.0f;
    stick.callReset();
    hoop_stopReadySound();
    hoop_stopDashSound();
    EffectHandle_stop(&readyGlow, 1);
    HitList_deleteAll(D_00697CF8);
}

/* The hoop is full from now on. */
inline void Hoop::fill()
{
    updatesLeft = fullUpdates;
    extraUpdates = (s32)(playerSettings->hoopExtraTime * game_pictureRate);
}

/* The player can run now: the hoop is full, and the player neither lies nor is in the air. */
inline bool Hoop::isReady()
{
    return fullness() > 0.0f && !PlayerBody_isInAir(player) && !player->lying && pauseUpdates == 0;
}

inline Hoop::~Hoop()
{
    stop();
    EffectHandle_remove(&glow);
    EffectHandle_remove(&readyGlow);
    theHoop = 0;
}

/* Called when the hoop is shown or hidden. A hidden one is empty. */
inline void Hoop::setModelVisible(bool visible)
{
    ModelNode_setShown(model, visible);
    if (!visible)
        stop();
}

#ifndef HOOP_CLASSES_ONLY    /* set by the sources in src/game/gadgets/hoop/, which have compiler options of their own */

/* ---- HoopCharge ---- */

inline HoopCharge::~HoopCharge() {}

/* Runs the phase, once per frame. */
inline PlayerState *HoopCharge::update()
{
    return (this->*phase)();
}

/* The player stops and takes the pose. The motion gets the speed 0: charge() moves it. */
inline PlayerState *HoopCharge::begin()
{
    /* matching device: the player stays out of the register that this gets. */
    register PlayerBody *player asm("s1") = this->body;
    player->stateFlags = STATE_KEEPS_LANDING;
    player->action = ACTION_PERFORM;
    PlayerBody_closeGadgetSelect(player);
    PlayerBody_startSlide(player, -117.0f);
    startMotion(player, "hop_w_roll", 4, 0.0f);

    idleTime = 0.0f;
    lastTime = -1.0f;
    (u128 &)direction = (u128 &)smoothDirection = 0;
    phase = &HoopCharge::charge;
    return PlayerState_updateAll(this);
}

/* The matrix that takes back what m does. */
static inline Matrix inverse(const Matrix &m)
{
    Matrix result;
    return *Matrix_invert(&result, &m);
}

/* v with a length of 1. matching device: as normalize, but the result takes the place of v. */
static inline Vector unitOf(Vector v)
{
    Vector r = __builtin_mips5900_vmul(15, v, v, v);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, r, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, r);
}

/* Adds the time of one frame. */
static inline void countSeconds(f32 &time) { time += game_pictureTime; }

/* Sets the motion to the place that fits the stick: the whole motion is one turn. */
inline PlayerState *HoopCharge::charge()
{
    PlayerBody *player = this->body;
    f32 still = 0.0f;
    if (!isSliding(player))
        PlayerBody_slowDown(player, still);

    MotionPlayer *layer = PlayerBody_getMotion(player)->layers;
    f32 length = layer->current->clip.part.end;
    s32 turning = PlayerBody_hasInput(player, INPUT_AIM);
    if (turning) {
        Matrix toPlayer = inverse(*(Matrix *)PlayerBody_getModelMatrix(player));
        Vector pushed = transform(toPlayer, (Vector)withW(PlayerBody_getRightDirection(player), still));
        direction = normalize(pushed);
        smoothDirection = add(scale(direction, 0.5f), scale(smoothDirection, 0.5f));
    } else {
        lastTime = -1.0f;
    }

    Vector now = unitOf(smoothDirection);
    f32 angle = hoop_getAngle(-getZ(now), getX(now));
    f32 time = length * (angle + PI) * 0.15915494f;
    layer->current->time = time;
    if (turning && length * 0.1f < absolute(lastTime - time))
        PlayerEffects_playSoundAtBody(&player->effects, "Mech_Hoop_Kaiten");
    lastTime = time;

    if (PlayerBody_hasInput(player, INPUT_AIM))
        idleTime = 0.0f;
    countSeconds(idleTime);
    if (idleTime >= game_pictureTime * 20.0f || PlayerBody_hasInput(player, INPUT_MOVE) || player->costume->gadget != GADGET_HOOP)
        return PlayerStand_create(player, 8);

    StateRequest allowed;
    allowed.flags = REQUEST_JUMP | REQUEST_LIE;
    allowed.frame = -1.0f;
    allowed.blendFrames = 6;
    return playerState_createFromInput(player, allowed);
}

/* ---- HoopDash ---- */

static const Name16 HOOP_DASH = {"HoopDash"};

inline HoopDash::HoopDash(PlayerBody *player)
    : PlayerState(HOOP_DASH.name, player), phase(&HoopDash::begin), updatesToSpeed(0), updatesToDust(0), cameraRoll(0.0f)
{
    camera.dash = this;
}

/* The same as rotationY. matching device: returns the matrix without a copy. */
static inline Matrix turnedAround(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = makeVec(c, 0.0f, -s, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return m;
}

/* v with another y. */
static inline Vector withHeight(Vector v, f32 y)
{
    u128 result = withY((u128)v, y);
    return (Vector)result;
}

/* Hits what is near: three spheres of 3 units, 7 units from the middle of the player and 8 above the ground, that turn around
 * the player. They are put to where the player will be in the next frame. */
inline void HoopDash::hit()
{
    PlayerBody *player = this->body;
    Vector place = add((Vector)player->position(),
                       withHeight(scale(withHeight((Vector)player->mover.velocity.flat.value, player->mover.velocity.height.value),
                                        player->frameTime),
                                  0.0f));
    Vector middle = add(place, (Vector)makeVec(0.0f, 8.0f, 0.0f, 0.0f));
    for (s32 i = 0; i < HOOP_HIT_PLACES; i++) {
        f32 direction = remainder(angle, 2.0943949f) + i * 2.0943949f;
        /* matching device: an empty loop keeps the angle in front of the zero that it is compared with. */
        while (0) { }
        Matrix m = turnedAround(wrapAngle(direction));
        s128 ahead = makeVec(0.0f, 0.0f, 7.0f, 0.0f);
        Vector place = add(middle, rotate(m, (Vector)ahead));
        HitSphere sphere;
        sphere.center = (u128)place;
        sphere.radius = 3.0f;
        (HitSphere &)hits[i] = sphere;
        f32 power = PlayerSettings_findMachine(playerSettings, "hop")->damage1;
        HitList_add(D_00697CF8, new HoopHit(this->body, serial, power, &hits[i]));
    }
}

/* Tells whether something has touched the zone since the last call, and where. */
static inline bool takeTouch(PlayerZone *zone, Matrix *place)
{
    bool touched = zone->active;
    zone->active = false;
    if (touched)
        *place = *(Matrix *)&zone->matrix;
    return touched;
}

/* A dash zone of the stage (a RangeSwitchEntity in the state "dashzone", State_dashzone_onTouch) marks the player's part "iZone" when the
 * player touches it: the hoop is full again. */
inline void HoopDash::refill()
{
    PlayerZone *zone = (PlayerZone *)currentPlayer->query(NAME16("iZone"));
    if (zone) {
        Matrix place;
        if (takeTouch(zone, &place))
            theHoop->fill();
    }
}

inline HoopDashCamera::~HoopDashCamera() {}

/* However the run ends, the hoop is empty. */
inline HoopDash::~HoopDash()
{
    theHoop->stop();
}

/* Runs the phase, once per frame. */
inline PlayerState *HoopDash::update()
{
    return (this->*phase)();
}

/* Somebody was hit: the player is thrown back by 30 units in 0.3 seconds, and the controller shakes ("hoophit"). The run goes on
 * after that. */
inline void HoopHit::onHit(s32 result)
{
    PlayerBody *player = this->player;
    PlayerBody_startPush(player, (Vector)direction, easeOut, -30.0f, 0.3f);
    PlayerBody_startHitStop(player, 0); /* no stop */
    PlayerEffects_playSound(&player->effects, "COM2_PC_Damage_Electric");
    PlayerEffects_vibrate(&player->effects, 11, 0.8f);
    PlayerEffects_raiseDust(&player->effects, 4);
}

/* Called every frame during the run. The picture goes half of the way to the roll of the dash, probably per frame. */
inline void HoopDashCamera::aim(FollowCamera *camera)
{
    camera->settings.roll = dash->cameraRoll;
    camera->settings.rollRate = 0.5f;
}

#endif

#endif
