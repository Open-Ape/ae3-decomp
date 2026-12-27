/*
 * The Dash Hoop. The gadget itself, its sounds, what makes its objects, and most phases of the run.
 * include/game/gadgets/hoop.h has the classes and the other functions that the original had inside them.
 * docs/game/gadgets/hoop.md describes the course of a dash.
 */

#define SIMD_VECTOR_AS_FLOATS   /* simd::Vector is the plain vector type of the compiler here */
#include "game/gadgets/hoop.h"
#include "m2c_ee_packed.h"

/* Two sounds go on until they are stopped: "GmcHoopReady_LP" while the hoop is full, "GmcHoopDash_LP" while the player runs. */
void hoop_startReadySound(const simd::Octaword *sound)
{
    if (!(u8)SHandle_isAlive(hoopReadySound))
        hoopReadySound = sound_play(sound);
}

void hoop_stopReadySound()
{
    if ((u8)SHandle_isAlive(hoopReadySound)) {
        SoundEffect_stop(SHandle_h2p(hoopReadySound), 1);
        hoopReadySound = SHandle_none();
    }
}

void hoop_startDashSound(const simd::Octaword *sound)
{
    if (!(u8)SHandle_isAlive(hoopDashSound))
        hoopDashSound = sound_play(sound);
}

void hoop_stopDashSound()
{
    if ((u8)SHandle_isAlive(hoopDashSound)) {
        SoundEffect_stop(SHandle_h2p(hoopDashSound), 0);
        hoopDashSound = SHandle_none();
    }
}

/* The hoop is taken: it is empty, and hangs a little askew at a random angle. */
void Hoop::onSelect()
{
    PlayerBody *owner = player;
    stop();
    PlayerBody_setHold(owner, 2);
    pauseUpdates = 0;
    offset = 0;
    bobAngle = 0.0f;
    unknown_B0 = 0.0f;
    sway.angle = randomUpTo(2.0f * PI);
    sway.turn = 20.0f * DEGREE;
    f32 tilt = randomRange(-1.0f, 1.0f);
    f32 height = getY((Vector)((Matrix *)&owner->joints[JOINT_WAIST])->row[3]);
    sway.tiltSpeed = 0.0f;
    sway.lastHeight = height;
    sway.height = height;
    sway.tilt = tilt;
}

/* The hoop is put away: it is empty, and its effects are removed at once. */
void Hoop::onDeselect()
{
    stop();
    EffectHandle_remove(&glow);
    EffectHandle_remove(&readyGlow);
}

/* The vector (x, y, z, w). matching device: as makeVec, but with the second pair as a plain 128-bit number. */
static inline s128 packedVector(f32 x, f32 y, f32 z, f32 w)
{
    VectorWords xy = (VectorWords)packPair(x, y);
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((VectorWords)zw, xy);
}

/* A turn around the x axis, as a matrix. */
static inline Matrix rotationX(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = packedVector(1.0f, 0.0f, 0.0f, 0.0f);
    u128 y = simd_Vector_make(0.0f, c, s, 0.0f);
    u128 z = simd_Vector_make(0.0f, -s, c, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return Matrix(m);
}

/* Puts the hoop around the waist, one unit above the joint, before it is drawn. A full one is half as wide again. */
void Hoop::attach()
{
    Matrix *waist = (Matrix *)&player->joints[JOINT_WAIST];
    Matrix turned = rotationY(sway.angle) * rotationX(sway.tilt * 0.523598671f);   /* 30 degrees */
    Matrix place = *waist * turned;
    f32 full = fullness();
    Vector middle = (Vector)place.row[3];
    s128 up = packedVector(0.0f, 1.0f, 0.0f, 0.0f);
    Vector raised = add(middle, (Vector)up);
    sway.height = getY(middle);
    Vector position = add(raised, (Vector)offset);
    place.row[3] = (u128)position;
    f32 size = full * 0.5f + 1.0f;
    s128 factors = packedVector(size, 1.0f, size, 0.0f);
    Matrix widening = scaling(factors);
    Matrix sized = place * widening;
    ModelNode_setMatrix(model, &sized);
}

/* The player's clothes make their hoop. */
Hoop *Hoop_create(PlayerBody *player)
{
    return new Hoop(player);
}

inline HoopCharge::HoopCharge(PlayerBody *player) : PlayerState(NAME16("HoopCharge"), player), phase(&HoopCharge::begin) {}

/* What the player does when the hoop is in the hand: with a full one a HoopDash begins, with an empty one a HoopCharge if the
 * player stands idle and pushes the right stick. Else nothing (0). The usual state of the player (NormalCostumeState_chooseAttack) calls it
 * every frame, also during a HoopDash, but not while STATE_NO_GADGET is set. */
PlayerState *hoop_createAction(const PlayerState *state)
{
    PlayerBody *player = state->body;
    PlayerState *next = 0;
    StickMeter *stick = &theHoop->stick;
    stick->update();
    if (!sameName(state->inner->name, NAME16("HoopDash"))) {
        if (theHoop->isReady())
            next = new HoopDash(player);
        else if (PlayerBody_playsIdleMotion(player) && PlayerBody_hasInput(player, INPUT_AIM))
            next = new HoopCharge(player);
    }
    return next;
}

/* The compiler makes this one and hoop_initialize for the variables of a file that need code to get their first value. */
void hoop_initializeVariables(s32 initialize, s32 priority)
{
    if (((priority ^ 0xFFFF) | (initialize ^ 1)) == 0) {
        hoopReadySound = 0;
        hoopDashSound = 0;
    }
}

/* The angle of a point, counted from the first axis (atan2 with the arguments the other way round). */
f32 hoop_getAngle(f32 x, f32 y)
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

void hoop_initialize()
{
    hoop_initializeVariables(1, 0xFFFF);
}

/* ---- The phases of HoopDash. The first one and beginRun are in hoop/run/HoopDash_begin.cpp. ---- */

/* The player brakes and stands. */
PlayerState *HoopDash::beginWait()
{
    PlayerBody *player = this->body;
    /* matching device: makes no code, but the compiler writes the constant for wait() in front of those of this function. In the
     * original HoopDash::begin had it already. */
    if (false)
        phase = &HoopDash::beginRun;
    PlayerBody_getMotionPlayer(player);
    PlayerBody_playStanding(player, 6);
    PlayerBody_startSlide(player, -156.0f);
    phase = &HoopDash::wait;
    return PlayerState_updateAll(this);
}

/* The player stands with the full hoop until the left stick is pushed half of the way. */
PlayerState *HoopDash::wait()
{
    PlayerBody *player = this->body;
    if (!isSliding(player))
        PlayerBody_slowDown(player, 0.0f);
    if (PlayerBody_getLeftLength(player) >= 0.5f) {
        phase = &HoopDash::beginRun;
        return PlayerState_updateAll(this);
    }
    StateRequest allowed;
    allowed.flags = REQUEST_JUMP | REQUEST_LIE;
    allowed.frame = -1.0f;
    allowed.blendFrames = 6;
    if (player->costume->gadget != GADGET_HOOP)
        allowed.flags = REQUEST_REST | REQUEST_JUMP | REQUEST_LIE;
    return playerState_createFromInput(player, allowed);
}

/* Brakes the player: 1 is 78 units per second each second, 0 ends the braking. */
static inline void brake(PlayerBody *player, f32 strength) { PlayerBody_startSlide(player, strength * -78.0f); }

/* The value of a tween has reached its end. */
static inline bool isOver(const Tween &tween) { return tween.duration <= tween.time; }

/* A number that is not below 1. matching device: in the one instruction that the EE has for the larger of two numbers. */
static inline s32 atLeastOne(s32 number)
{
    s32 one = 1;
    __asm__("pmaxw %0,%1,%0" : "+r"(one) : "r"(number));
    __asm__("sll %0,%1,0" : "=r"(number) : "r"(one));
    return number;
}

/*
 * The player runs to where the left stick points, leaning into the curves. A wall pushes the player back and costs 0.58 seconds
 * of the hoop, but never the last update of it. Without the stick the player slows down and nobody is hit.
 */
PlayerState *HoopDash::run()
{
    PlayerBody *player = this->body;
    if (--updatesToSpeed == 0) {
        f32 none = 0.0f;
        brake(player, none);
        startMotion(player, "hop_w_dash", 20, 1.7f);
        PlayerEffects_raiseDust(&player->effects, 4);
        PlayerEffects_playSound(&player->effects, "Mech_Dush_Start");
        PlayerEffects_playSoundAtBody(&player->effects, "COM3_Glide_Cloth_Open");
        cameras_shake(0.5f, 5.0f, 1.0f, none);
        screenGhost_start(0.3f, 0.3f);
    }
    angle += game_pictureTime * 30.0f;
    if (!PlayerBody_hasInput(player, INPUT_MOVE)) {
        PlayerBody_slowDown(player, 0.9f);
        updatesToSerial = 8;
    } else {
        PlayerBody_turnToLeft(player, 10.471973f);                                 /* 600 degrees */
        PlayerBody_lean(player, 0.6108651f, 0.3f, 10.0f, 0.1f);                    /* 35 degrees */
        if (updatesToSpeed <= 0) {
            if (isOver(player->push)) {
                f32 acceleration = playerSettings->hoopAccel;
                PlayerBody_accelerate(player, acceleration, playerSettings->hoopSpeed);
                if (player->groundEvents & GROUND_WALL) {
                    Vector normal = (Vector)player->wallNormal;
                    if (absolute(getY(normal)) < 0.34202f) {           /* steeper than 70 degrees */
                        Vector heading = PlayerBody_getFlatDirection(player);
                        Vector away = subtract(normal, heading);
                        /* matching device: one more use, which decides the register. */
                        asm("" : "+j"(away));
                        u128 back = withY((u128)away, 0.0f);
                        f32 distance = greater(PlayerBody_getFlatSpeed(player) * player->frameTime * 10.0f, 7.0f);
                        PlayerBody_startPush(player, (Vector)back, easeOut, distance, 0.25f);
                        theHoop->updatesLeft =
                            atLeastOne(theHoop->updatesLeft - (s32)(playerSettings->hoopPenaltyTime * game_pictureRate));
                        Vector zero = subtract(vf0, vf0);
                        Vector front = subtract(zero, (Vector)back);
                        PlayerEffects_playReflect(&player->effects, (Vector)player->joints[JOINT_WAIST].position, front, 1.5f);
                        PlayerEffects_playSound(&player->effects, "COM2_PC_Damage_Electric");
                        PlayerEffects_vibrate(&player->effects, 11, 0.7f);
                    }
                }
            }
            if (updatesToSpeed <= 0)
                cameraRoll = player->mover.lean.value * -0.2f;
        }
        if (--updatesToDust == 0) {
            updatesToDust = updatesOf(12.499998f);
            PlayerEffects_makeStep(&player->effects, 0);
            PlayerEffects_addSmoke(&player->effects, 0.05f);
        }
        if (--updatesToSerial <= 0) {
            updatesToSerial = 8;
            serial = newSerial();
        }
        hit();
    }
    refill();
    StateRequest allowed;
    s32 what = REQUEST_JUMP | REQUEST_LIE;
    if (theHoop->fullness() <= 0.0f || player->costume->gadget != GADGET_HOOP)
        what = REQUEST_REST | REQUEST_JUMP | REQUEST_LIE;
    allowed.flags = what;
    allowed.frame = -1.0f;
    allowed.blendFrames = 6;
    return playerState_createFromInput(player, allowed);
}
