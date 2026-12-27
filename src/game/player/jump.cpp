/*
 * How the player leaves the ground and comes back: landing, and the states "Jump", "Fall", "HipDrop" and "Somersault".
 *
 * A jump: R1 or R2 is pressed; he bends his knees for 7 frames (5 while he runs), gets 131.868 units per second upwards and flies.
 * PlayerBody_moveInAir slows him down and pulls him back; if the button is let go early, the jump gets lower. Between 9 units
 * above the start on the way up and 7 on the way down he can jump once more. On the ground, PlayerBody asks
 * playerState_createAfterLanding what comes next.
 */
#include "game/player/player.h"
#include "game/player/jump.h"
#include "random_range.h"
#include "motion_time.h"

/* The hit of a hip drop on the way down: an object in the list of all attacks. */
struct HipDropHit {
    void *const *methods;
    u8 pad04[0x5C];
    PlayerBody *body;           /* 0x60 */
    u8 pad64[0xC];
};                              /* 0x70 */

extern "C" {
void *_Znwj(u32 size);

PlayerState *PlayerCostumeState_takeEnergy(PlayerState *state, f32 damage);         /* hurts him; the state that shows it, or 0 */
PlayerState *PlayerPressedDamage_create(PlayerBody *body, bool, s32 frames);     /* he lies on the ground for a moment */
void *attrVolumes_find(u128 point);                                    /* the water at a point, 0: there is none */

/* Attacks */
extern void *D_00697CF8;                                            /* the list of all attacks */
extern void *const HipDropHit_vtable[];                                    /* the methods of HipDropHit */
void GadgetHit_construct_base(HipDropHit *hit, PlayerBody *body, s64 number, f32 damage, const void *ignored, const HitSphere *from,
    const HitSphere *to);
void HitList_add(void *attacks, HipDropHit *hit);                 /* adds it */
void HitList_deleteAll(void *attacks);                                  /* removes those that belong to this state */
}

extern "C" void *const PlayerHipDrop_methods[] asm("_ZTV13PlayerHipDrop");    /* the table of the virtual methods */

static const ShortName JUMP = { "Jump" };
static const ShortName FALL = { "Fall" };
static const ShortName HIP_DROP = { "HipDrop" };
static const ShortName SOMERSAULT = { "Somersault" };

static inline f32 leastOf(f32 a, f32 b)
{
    f32 r;
    /* matching device: the smaller one in this order of the operands. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/*
 * Landing
 */

extern "C" {

void PlayerBody_land(PlayerBody *self)
{
    if (PlayerBody_isJump(self, self->air) && !self->swimming)
        PlayerEffects_makeStep(&self->effects, STEP_LAND);

    f32 zero = 0.0f;
    self->air = AIR_NONE;
    self->movement = withY(self->movement, zero);
    self->setRiseSpeed(zero);
    PlayerBody_startSlide(self, zero * -78.0f);
    if (self->gliding) {
        StickInput *sticks = self->sticks;
        /* matching device: the sticks are looked up before the flag is cleared. */
        asm("" : "+r"(sticks) : : "memory");
        self->gliding = false;
        sticks->rightTime = zero;
        sticks->rightTurns = 0;
    }
    self->letGo = false;
    f32 height = self->mover.position.height.value;
    self->takeOffPosition = Vector_withHeight(self->mover.position.flat.value, height);
    self->ground.origin = withW(self->position(), 1.0f);
}

/*
 * What follows when his feet reach the ground. After a fall of 200 units or more he is hurt (10) or lies there for a moment;
 * "Die" and the hip drop go on; usually he plays a landing and stands. Asked by PlayerBody for the state that is active.
 */
PlayerState *playerState_createAfterLanding(PlayerState *state)
{
    PlayerBody *body = state->body;
    s32 air = body->air;
    Vec position = (Vec)body->position();
    Vec fallen = subtract(*(Vec *)&body->fallPosition, position);
    f32 depth = getY(fallen);
    s32 deep = false;
    if (200.0f <= depth && (body->action ^ ACTION_DIE) != 0) {
        if ((u32)air - AIR_JUMP >= 4) {
            /* matching device: a jump stays here in place of a conditional move. */
            asm volatile("");
        } else {
            deep = true;
        }
    }
    if ((u8)deep) {
        PlayerBody_land(body);
        PlayerState *next = PlayerCostumeState_takeEnergy(state, 10.0f);
        if (!next)
            next = PlayerPressedDamage_create(body, true, updatesOf(40.499996f));
        return next;
    }

    u128 velocity = withY(body->mover.velocity.flat.value, body->mover.velocity.height.value);
    PlayerBody_land(body);
    if (body->stateFlags & STATE_KEEPS_LANDING)
        return 0;
    static const ShortName DIE = { "Die" };
    if (sameName(state->name, DIE) || air == 8) {
        body->setRiseSpeed(0.0f);
        /* matching device: the speed is stored before the answer. */
        asm volatile("" : : : "memory");
        return 0;
    }
    setVelocity(body, velocity);
    PlayerState *next = playerState_createLanded(body);
    /* matching device: one way out of the function. */
    asm("" : "+r"(next));
    return next;
}

PlayerState *playerState_createLanded(PlayerBody *body)
{
    PlayerBody_playLanding(body);
    PlayerBody_land(body);
    return PlayerStand_create(body, 8);
}

/* The motion of landing, with a bend of the knees if he was faster than 210 units per second. Then he stands. */
void PlayerBody_playLanding(PlayerBody *body)
{
    bool fast = body->mover.velocity.height.value < -210.0f;
    const char *name = !fast ? "jp1_?_land" : "jp2_?_land";
    playOnce(body, playerMotion_makeWhole(PlayerBody_getMotionName(body, name, -1)), 0, 1.0f);
    PlayerBody_playStanding(body, 4);
}

s32 PlayerBody_wantsJump(PlayerBody *body)
{
    s32 wants = false;
    if (PlayerBody_hasInput(body, INPUT_JUMP))
        wants = !body->noJump;
    return wants;
}

/* L3 in the air, while the left stick is not pushed far. He must be 7.5 units above the ground and 6 above water. */
s32 PlayerBody_wantsHipDrop(PlayerBody *body)
{
    s32 pressed = PlayerBody_hasInput(body, INPUT_LIE_PRESSED);
    s32 still = PlayerBody_getLeftLength(body) < 0.9f;
    s32 air = body->air;
    /* matching device: one register for the test of the height and for the answer. */
    register s32 may asm("t5") = false;
    if (air == AIR_JUMP)
        goto check;
    if (air == AIR_SECOND_JUMP)
        goto check;
    if (air == AIR_FALL)
        goto check;
    if (air == AIR_FLYER) {
check:
        if (body->ground.distance >= 7.5f)
            may = true;
    }
    if (pressed && still && may) {
        LiquidArea *water = (LiquidArea *)attrVolumes_find(body->ground.point);
        may = true;
        if (!water)
            return may;
        if (getY(body->position()) - water->height >= 6.0f)
            return may;
    }
    may = false;
    return may;
}

}

/*
 * "Jump"
 */

inline PlayerJump::PlayerJump(PlayerBody *body, PlayerAir air, f32 crouchPart, f32 power)
    : PlayerState(JUMP, body), step(&PlayerJump::begin), crouchFrames(0), crouchPart(crouchPart), power(power), air(air)
{
}

/* air: AIR_JUMP, or AIR_SECOND_JUMP to begin with the second one. crouchPart: 1.0, or 0.0 to take off at once. */
extern "C" PlayerState *PlayerJump_create(PlayerBody *body, PlayerAir air, f32 crouchPart, f32 power)
{
    return new PlayerJump(body, air, crouchPart, power);
}

extern "C" PlayerState *PlayerJump_createSecond(PlayerBody *body)
{
    return new PlayerJump(body, AIR_SECOND_JUMP, 1.0f, 0.0f);
}

/* The first step, begin, is in jump/PlayerJump_begin.cpp. */

/* He gets slower while he bends his knees. The monkey button still counts: then he puts a costume on. */
PlayerState *PlayerJump::crouch()
{
    PlayerBody *body = this->body;
    if (mayPutCostumeOn(body))
        return Dress_create(body);
    PlayerBody_slowDown(body, 0.8f);
    body->setRiseSpeed(0.0f);
    PlayerBody_lean(body, 0.08726645f, 0.03f, 10.0f, 0.25f);
    if (--crouchFrames == 0) {
        step = &PlayerJump::takeOff;
        return PlayerState_updateAll(this);
    }
    return 0;
}

/* His feet leave the ground. The speed to the side depends on how long he has been running: 13 frames for all of it. */
PlayerState *PlayerJump::takeOff()
{
    Frame frame;
    PlayerBody *body = this->body;
    body->action = ACTION_JUMP;
    if (body->unknown_838 >= 0.25f)
        PlayerEffects_makeStep(&body->effects, STEP_JUMP);
    PlayerBody_leaveGround(body, air);

    u128 velocity = 0;
    PlayerFace_setMood(&body->face, 10);
    body->stopTurning();
    if (PlayerBody_hasInput(body, INPUT_MOVE)) {
        u128 direction = PlayerBody_getLeftDirection(body);
        f32 speed = body->runTime / (game_pictureTime * 13.0f);
        speed = leastOf(speed, 1.0f) * 0.66666f;
        speed *= playerSettings->jumpSpeed;
        Vec flat = scale((Vec)direction, speed);
        velocity = (u128)flat;
    }
    f32 rise = power == 0.0f ? playerSettings->jumpPower : power;
    setVelocity(body, withY(velocity, rise));
    playing(body)->speed = 1.0f;
    step = &PlayerJump::fly;
    return PlayerState_updateAll(this);
}

/* In the air. The jump button begins the second jump if he is not too high or too low for it. */
PlayerState *PlayerJump::fly()
{
    PlayerBody *body = this->body;
    if (PlayerBody_hasInput(body, INPUT_JUMP) && body->air == AIR_JUMP && PlayerBody_canJumpAgain(body)) {
        step = &PlayerJump::jumpAgain;
        return PlayerState_updateAll(this);
    }
    return moveInAir();
}

/* The second jump: a part of the speed to the side stays, the speed upwards is the full one again. He turns over. */
PlayerState *PlayerJump::jumpAgain()
{
    PlayerBody *body = this->body;
    body->action = ACTION_JUMP;
    body->air = AIR_SECOND_JUMP;
    u128 carried;
    if (PlayerBody_hasInput(body, INPUT_MOVE)) {
        f32 pushed = PlayerBody_getLeftLength(body);
        Vec part = scale((Vec)withY(body->mover.velocity.flat.value, body->mover.velocity.height.value),
            pushed * playerSettings->jump2SpeedFactor);
        carried = (u128)part;
    } else {
        Vec part = scale((Vec)withY(body->mover.velocity.flat.value, body->mover.velocity.height.value), 0.5f);
        carried = (u128)part;
    }
    PlayerEffects *effects = &body->effects;
    setVelocity(body, withY(carried, playerSettings->jump2Power));

    playOnce(body, playerMotion_make("jp2_s", MotionPart(1.0f, 1.0f)), 0, 1.0f);

    /* What he shouts, by costume. The list of lines is one shorter in the Japanese version. */
#ifdef VERSION_SCPS_15096
    const s32 lines[8] = { 2, 44, 2, 42, 2, 45, 44, 44 };
#else
    const s32 lines[8] = { 2, 45, 2, 43, 2, 46, 45, 45 };
#endif
    PlayerEffects_say(effects, lines[player_getCostume()]);
    puffDone = false;
    step = &PlayerJump::flyAgain;
    return PlayerState_updateAll(this);
}

/* In the air after the second jump. The boy turns over more slowly than the motion was made. */
PlayerState *PlayerJump::flyAgain()
{
    PlayerBody *body = this->body;
    if (!PlayerBody_isMotionOver(body) && player_getCharacter() == CHARACTER_BOY)
        playing(body)->speed = 0.7f;
    if (!puffDone) {
        if (PlayerBody_getMotionFrame(body) >= 4.0f) {
            puffDone = true;
            PlayerEffects_playAirJump(&body->effects, 6.0f);
        }
    }
    return moveInAir();
}

static inline bool isRising(PlayerBody *body) { return body->mover.velocity.height.value >= 0.0f; }
static inline bool isFalling(PlayerBody *body) { return !isRising(body); }

/* What both do in each frame: gravity, turning with the stick, a costume, a hip drop. On the way down he takes hold of bars. */
PlayerState *PlayerJump::moveInAir()
{
    PlayerBody *body = this->body;

    PlayerBody_moveInAir(body);
    if (PlayerBody_getLeftLength(body) > 0.0f)
        PlayerBody_turnToLeft(body, body->airTurnSpeed);
    else
        body->stopTurning();
    if (mayPutCostumeOn(body))
        return Dress_create(body);
    if (PlayerBody_wantsHipDrop(body))
        return PlayerHipDrop_create(body);
    if (isFalling(body)) {
        PlayerState *next = playerState_createHolding(body);
        if (next)
            return next;
    }
    if (isFalling(body))
        PlayerFace_setMood(&body->face, 0);
    return 0;
}

/*
 * "Fall"
 */

inline PlayerFall::PlayerFall(PlayerBody *body, bool swaysArms, f32 slowDown, f32 speed)
    : PlayerState(FALL, body), step(&PlayerFall::begin), slowDown(slowDown), speed(speed), swaysArms(swaysArms)
{
}

/* slowDown: how much of the speed along the ground stays. speed: upwards. */
extern "C" PlayerState *PlayerFall_create(PlayerBody *body, bool swaysArms, f32 slowDown, f32 speed)
{
    return new PlayerFall(body, swaysArms, slowDown, speed);
}

PlayerState *PlayerFall::begin()
{
    ClipSpace swaying;
    PlayerBody *body = this->body;
    body->stateFlags = STATE_NO_FALL;
    body->action = ACTION_JUMP;
    PlayerBody_leaveGround(body, AIR_FALL);
    PlayerBody_slowDown(body, slowDown);
    body->setRiseSpeed(speed);

    if (swaysArms) {
        s32 start = (s32)randomRange(22.0f, 36.0f);
        f32 slow = randomRange(0.1f, 0.4f);
        s32 blend = (s32)randomRange(14.0f, 24.0f);
        MotionPart part(slow, (f32)start);
        playerMotion_makeInto(&swaying, "jp1_s", part);
        started(MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(body), swaying, blend, 1.0f))->once = true;
    } else {
        MotionPart part(1.0f, 17.0f);
        ClipSpace clip;
        playerMotion_makeInto(&clip, "jp1_s", part);
        started(MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(body), clip, 0, 1.0f))->once = true;
    }
    step = &PlayerFall::fall;
    return PlayerState_updateAll(this);
}

/* Falls until he lands. A hip drop is possible, and he can take hold of a bar or a hanger. */
PlayerState *PlayerFall::fall()
{
    PlayerBody *body = this->body;
    PlayerBody_moveInAir(body);
    PlayerBody_accelerate(body, playerSettings->jump2Accel, playerSettings->jump2Speed);
    if (PlayerBody_wantsHipDrop(body))
        return PlayerHipDrop_create(body);
    if (isFalling(body)) {
        PlayerState *next = playerState_createHolding(body);
        if (next)
            return next;
    }
    return 0;
}

/*
 * "HipDrop"
 */

/*
 * The constructor: step is begin, everything else 0. It is written as a function because the executable stores one of the flags
 * before the fields of the base class.
 */
extern "C" void PlayerHipDrop_construct(PlayerHipDrop *self, PlayerBody *body)
{
    self->name = HIP_DROP;
    self->withNet = false;
    self->body = body;
    self->sphere.center = 0;
    self->step = &PlayerHipDrop::begin;
    self->inner = 0;
    *(void *const **)self = PlayerHipDrop_methods + 2;
    (bool &)self->isTop = false;
    (bool &)self->wantsTop = false;
    (bool &)self->innerChanged = false;
    self->sphere.radius = 0.0f;
    self->frames = 0;
    self->soundFrames = 0;
    /* matching device: this flag comes last. */
    asm volatile("" : : : "memory");
    self->withClub = false;
}

/* His body is upright again and the attack is over, however the drop ends. */
PlayerHipDrop::~PlayerHipDrop()
{
    Mover_reset(&body->mover);
    HitList_deleteAll(D_00697CF8);
}

extern "C" PlayerState *PlayerHipDrop_create(PlayerBody *body)
{
    return new PlayerHipDrop(body);
}

/*
 * A short hop upwards, with which he turns over once: 12 frames, with the club 19. The club or the net in his hand swings along: it
 * is a state inside this one.
 */
PlayerState *PlayerHipDrop::begin()
{
    ClipSpace clip;
    /* matching device: both swings take the number from the same register. */
    register s32 kinds asm("s6") = 8;
    asm("" : "+r"(kinds));
    PlayerBody *body = this->body;
    body->stateFlags = STATE_NO_GADGET | STATE_KEEPS_LANDING | STATE_NO_FALL;
    body->action = ACTION_HIP_DROP;
    PlayerBody_closeGadgetSelect(body);
    PlayerBody_leaveGround(body, AIR_HIP_DROP);

    setVelocity(body, makeVecHighFirst(0.0f, 12.0f, 0.0f, 0.0f));
    f32 firstFrame = 27.0f;
    frames = updatesOf(12.499998f);
    soundFrames = updatesOf(8.499998f);
    spinSpeed = 30.543257f;
    MotionPart part(0.2f, firstFrame, 29.0f);
    playerMotion_makeInto(&clip, "smr_w", part);
    started(MotionPlayer_queueMotion(PlayerBody_getMotionPlayer(body), clip, 2, 1.0f))->once = true;
    if (!player_getCostume()) {
        s32 gadget = body->costume->gadget;
        if (gadget == GADGET_CLUB) {
            ClubReach club;
            f32 damage = playerSettings->costume->damageSp4;
            club.from = 28.4f;
            club.to = 99.0f;
            club.kinds = kinds;
            club.radius = 5.0f;
            club.damage = damage;
            PlayerState_setInner(this, ClubAttack_create(body, &club));
            withClub = true;
            frames = updatesOf(19.499998f);
            spinSpeed = 40.142567f;
        } else if (gadget == GADGET_NET) {
            NetReach net;
            u128 direction = body->mover.facing;
            withNet = true;
            net.offset = body->position();
            net.direction = direction;
            net.kinds = kinds;
            net.range = 20.0f;
            net.angle = 0.6108651f;
            net.height = 25.0f;
            s32 updates = updatesOf(17.499998f);
            PlayerState_setInner(this, NetCatch_create(body, &net, 1, CATCH_IN_HIP_DROP, updates, 0, 4));
        }
    }
    PlayerEffects_say(&body->effects, 4);
    PlayerEffects_playSoundAtBody(&body->effects, "Mech_Get_Ami_Swing");
    step = &PlayerHipDrop::spin;
    return PlayerState_updateAll(this);
}

/* He turns around the middle of his body. While the net holds a monkey he hangs in the air. */
PlayerState *PlayerHipDrop::spin()
{
    Frame frame;
    PlayerBody *body = this->body;

    AngleTween_turn(&body->mover.tilt, spinSpeed, -3.1415927f, 3.1415927f);
    body->mover.pivot = player_getCharacter() == CHARACTER_BOY ? makeVec(0.0f, 7.0f, 1.0f, 0.0f) : makeVec(0.0f, 6.0f, 6.0f, 0.0f);
    if (withNet && !innerChanged)
        body->setRiseSpeed(0.0f);
    if (--soundFrames == 0) {
        s64 number = D_006A2F28++;
        hitNumber = number;
        soundFrames = updatesOf(12.499998f);
        body->stateFlags &= ~STATE_UNKNOWN_2000;
        PlayerEffects_playSoundAtBody(&body->effects, "Mech_Get_Ami_Swing");
    }
    if (--frames == 0) {
        step = &PlayerHipDrop::startDrop;
        return PlayerState_updateAll(this);
    }
    return checkGadget();
}

/* Down he goes. */
PlayerState *PlayerHipDrop::startDrop()
{
    Frame frame;
    PlayerBody *body = this->body;
    f32 zero = 0.0f;
    u128 velocity = makeVec(zero, -18.0f, zero, zero);

    body->setFlatSpeed(Vector_withHeight(velocity, zero));
    f32 rise = simd_getY(velocity);
    body->stateFlags &= ~STATE_UNKNOWN_2000;
    body->setRiseSpeed(rise);
    s64 number = D_006A2F28++;
    hitNumber = number;
    frames = updatesOf(5.49999857f);
    if (player_getCharacter() == CHARACTER_GIRL) {
        f32 angle = -0.17453291f;
        body->mover.tilt.value = angle;
        body->mover.tilt.end = angle;
        body->mover.tilt.start = angle;
        body->mover.tilt.duration = zero;
        body->mover.tilt.time = zero;
        body->mover.pivot = makeVec(zero, 3.0f, 4.0f, zero);
    }
    step = &PlayerHipDrop::drop;
    return PlayerState_updateAll(this);
}

/* On the way down, 24 units per second faster in each frame (at most 360), a ball around his feet hits what it touches. */
PlayerState *PlayerHipDrop::drop()
{
    Frame frame;
    PlayerBody *body = this->body;

    if (body->air == AIR_NONE) {
        step = &PlayerHipDrop::hitGround;
        return PlayerState_updateAll(this);
    }
    f32 radius = 6.0f;
    f32 change = -24.0f;
    if (withNet && !innerChanged) {
        radius = change = 0.0f;
        body->mover.shift = makeVecHighFirst(0.0f, -5.0f, 0.0f, 0.0f);
        body->setRiseSpeed(change);
    }
    if (radius != 0.0f) {
        HitSphere *ball = &sphere;
        u128 position = Vector_withHeight(body->mover.position.flat.value, body->mover.position.height.value);
        u128 offset = simd_Vector_make(0.0f, 0.0f, 0.0f, 0.0f);
        Vec center = add((Vec)position, (Vec)offset);
        ball->center = (u128)center;
        sphere.radius = radius;
        f32 damage = playerSettings->costume->damageHip1;
        HipDropHit *hit = (HipDropHit *)_Znwj(sizeof(HipDropHit));
        GadgetHit_construct_base(hit, body, hitNumber, damage, 0, ball, ball);
        hit->methods = HipDropHit_vtable;
        hit->body = body;
        HitList_add(D_00697CF8, hit);
    }
    f32 limit = 360.0f;
    body->mover.velocity.height.time = 0.0f;
    f32 speed = ((body->mover.velocity.height.value + change) >? -limit) <? limit;
    /* matching device: the two times are stored around the speed. */
    asm("" : "+f"(speed) : : "memory");
    body->mover.velocity.height.start = body->mover.velocity.height.end = body->mover.velocity.height.value = speed;
    body->mover.velocity.height.duration = 0.0f;
    return checkGadget();
}

/* On the ground: the picture and the controller shake; he sits for 15 frames. */
PlayerState *PlayerHipDrop::hitGround()
{
    PlayerBody *body = this->body;
    PlayerEffects *effects = &body->effects;
    f32 zero = 0.0f;

    Mover_reset(&body->mover);
    body->stateFlags &= ~STATE_NO_FALL;
    body->action = ACTION_HIP_DROP;
    body->setFlatSpeed(Vector_withHeight(0, zero));
    body->setRiseSpeed(simd_getY(0));
    frames = updatesOf(15.499998f);
    playOnce(body, playerMotion_makeWhole("hip_s_up"), 0, 0.2f);
    PlayerEffects_playSoundAtBody(effects, "COM2_HipAttack");
    PlayerEffects_playSoundAtBody(effects, "COM2_Landing_M");
    PlayerEffects_makeStep(effects, STEP_SHOCK);
    cameras_shake(0.8f, 3.0f, 0.6f, zero);
    PlayerEffects_vibrate(effects, 16, 1.0f);
    step = &PlayerHipDrop::getUp;
    return PlayerState_updateAll(this);
}

/* Then he gets up. From frame 20 of the motion on he can do something else. */
PlayerState *PlayerHipDrop::getUp()
{
    PlayerBody *body = this->body;
    if (--frames == 0) {
        playing(body)->speed = 1.0f;
        playing(body)->time = motionTime(3.0f);
    }
    PlayerState *next = checkGadget();
    if (next)
        return next;
    return playerState_createFromInput(this->body, StateRequest(REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_AIM | REQUEST_JUMP | REQUEST_LIE, 20.0f, 8));
}

/* The player can change the gadget in the middle of it: then the swing of the old one is over. */
PlayerState *PlayerHipDrop::checkGadget()
{
    s32 gadget = body->costume->gadget;
    if (withClub && gadget != GADGET_CLUB) {
        withClub = false;
        PlayerState_deleteInner(this);
    }
    if (withNet && gadget != GADGET_NET) {
        withNet = false;
        PlayerState_deleteInner(this);
    }
    return 0;
}

/*
 * "Somersault"
 */

inline PlayerSomersault::PlayerSomersault(PlayerBody *body)
    : PlayerState(SOMERSAULT, body), step(&PlayerSomersault::begin), withClub(false), withNet(false), hasTarget(false)
{
}

extern "C" PlayerState *PlayerSomersault_create(PlayerBody *body)
{
    return new PlayerSomersault(body);
}

/* First step: the motion of the roll begins. After 7 frames he leaves the ground. */
PlayerState *PlayerSomersault::begin()
{
    PlayerBody *body = this->body;

    body->stateFlags = STATE_NO_GADGET | STATE_KEEPS_LANDING | STATE_NO_FALL;
    body->action = ACTION_PERFORM;
    PlayerBody_closeGadgetSelect(body);
    body->stepPhase = 0;
    body->somersaultFrames = (s32)(game_pictureRate * 0.116667f);
    PlayerBody_startSlide(body, -312.0f);
    playOnce(body, playerMotion_make("smr_w", MotionPart(1.0f, 1.0f, 31.0f)), 4, 1.0f);
    step = &PlayerSomersault::crouch;
    return PlayerState_updateAll(this);
}

PlayerState *PlayerSomersault::crouch()
{
    PlayerBody *body = this->body;
    if (mayPutCostumeOn(body))
        return Dress_create(body);
    if (--body->somersaultFrames == 0) {
        step = &PlayerSomersault::leap;
        return PlayerState_updateAll(this);
    }
    return checkGadget();
}

/* Forward and up. As in a hip drop, the club or the net in his hand swings along. */
PlayerState *PlayerSomersault::leap()
{
    PlayerBody *body = this->body;
    PlayerBody_startPush(body, body->mover.facing, easeInOutEarly, 15.0f, 0.45f);
    riseSpeed = 100.0f;
    PlayerBody_leaveGround(body, AIR_SOMERSAULT);
    s64 number = D_006A2F28++;
    hitNumber = number;
    PlayerEffects_makeStep(&body->effects, STEP_JUMP);
    if (!player_getCostume()) {
        s32 gadget = body->costume->gadget;
        if (gadget == GADGET_CLUB) {
            ClubReach club;
            f32 damage = playerSettings->costume->damageSp3;
            club.kinds = -1;
            club.from = 24.0f;
            club.to = 30.0f;
            club.radius = 5.0f;
            club.damage = damage;
            PlayerState_setInner(this, ClubAttack_create(body, &club));
            withClub = true;
        } else if (gadget == GADGET_NET) {
            NetReach net;
            u128 direction = ((const VecUnion *)&body->mover.facing)->v;
            net.offset = 0;
            net.direction = direction;
            net.kinds = 8;
            net.range = 22.0f;
            net.angle = 0.78539807f;
            net.height = 15.0f;
            s32 updates = updatesOf(10.499998f);
            PlayerState_setInner(this, NetCatch_create(body, &net, 1, CATCH_IN_SOMERSAULT, updates, 0, 4));
            TargetList *targets = body->targets;
            withNet = true;
            hasTarget = targets->count > 0;
        }
    }
    PlayerEffects_say(&body->effects, 4);
    PlayerEffects_playSoundAtBody(&body->effects, "Mech_Get_Ami_Swing");
    step = &PlayerSomersault::fly;
    return PlayerState_updateAll(this);
}

/* In the air: 8 units per second slower upwards in each frame, until he comes down on his feet. */
PlayerState *PlayerSomersault::fly()
{
    PlayerBody *body = this->body;
    s32 netWorks = false;
    if (withNet)
        netWorks = innerChanged == 0;
    riseSpeed += -8.0f;
    body->setRiseSpeed(riseSpeed);
    if (!netWorks && !PlayerBody_isInAir(body)) {
            PlayerEffects *effects = &body->effects;
        playOnce(body, playerMotion_make("smr_w", MotionPart(1.0f, 31.0f)), 2, 1.0f);
        PlayerEffects_raiseDust(effects, STEP_SHOCK);
        if (!hasTarget) {
            body->action = ACTION_ATTACK;
            PlayerBody_startSlide(body, -234.0f);
            cameras_shake(0.6f, 2.0f, 0.5f, 0.0f);
            PlayerEffects_playSoundAtBody(effects, "COM2_HipAttack");
            PlayerEffects_vibrate(effects, 16, 1.0f);
        }
        step = &PlayerSomersault::getUp;
        return PlayerState_updateAll(this);
    }
    return checkGadget();
}

/* The end of the motion; from frame 48 on he can do something else. */
PlayerState *PlayerSomersault::getUp()
{
    PlayerState *next = checkGadget();
    if (next)
        return next;
    return playerState_createFromInput(body, StateRequest(REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_AIM | REQUEST_JUMP, 48.0f, 8));
}

PlayerState *PlayerSomersault::checkGadget()
{
    s32 gadget = body->costume->gadget;
    if (withClub && gadget != GADGET_CLUB) {
        withClub = false;
        PlayerState_deleteInner(this);
    }
    if (withNet && gadget != GADGET_NET) {
        withNet = false;
        PlayerState_deleteInner(this);
    }
    return 0;
}
