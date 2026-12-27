/*
 * The player is hit. PlayerEntity::onHit asks the costume (PlayerCostumeState_onHit), which writes the hit down; in the next update
 * PlayerCostumeState_reactToHit takes the energy and chooses the state that follows:
 *
 *   ground that hurts                          "SpringDamage"    jumps up
 *   power 0                                    "ZeroDamage"      is thrown up a little; "SlipDown" if it comes from behind
 *   power 20 or more, or a hit in the air      "HeavyDamage"     is thrown back and lies there, "PressedDamage" after a hit from behind
 *   anything else                              "LightDamage"     stays on his feet
 *   no energy left                             "Die", with a costume "Undress"
 */
#include "game/player/player.h"
#include "game/player/damage.h"
#include "game/player/camera_numbers.h"
#include "random_range.h"
#include "voice_line.h"

extern "C" {
void screenGhost_setRandomScale(f32 from, f32 to);                                       /* the picture gets larger for a moment, probably */

/* What a hit looks and sounds like: HurtEffect. matching device: the direction is handed over although the function does not read it. */
void PlayerEffects_playHurt(PlayerEffects *effects, s32 kind, u128 direction, f32 strength);
void PlayerEffects_sayWithEcho(PlayerEffects *effects, s32 line, s32 echoes, f32 seconds);  /* his voice, each echo at half the volume */
void PlayerEffects_startLoop(PlayerEffects *effects, const char *sound, s32 slot);    /* a sound that goes on */
void PlayerEffects_stopLoop(PlayerEffects *effects, s32 slot);                       /* ends one of his two loops */
void PlayerEffects_playSplash(PlayerEffects *effects);                                 /* he falls into water: splash and sound */
void PlayerEffects_playAtJoint(PlayerEffects *effects, void *handle, s32 joint, const char *effect, f32 size);  /* an effect that follows a PlayerJoint */
void *EffectHandle_playback(void *handle);                                          /* its entry in the table of effects */

/* The end of a stage */
s32 costumeMenu_isOpen();                                    /* the display of the stage is still there, probably */
void costumeMenu_cancel();                                   /* takes it away */
void stageCommand_killPlayer(s32 how);                            /* the stage ends without success */

Entity *rcCar_getCar();                                /* the radio-controlled car, 0: there is none */
s32 isPlayer(Entity *entity);

/* The table of hits (src/game/game/damage_config.cpp): for each kind of victim what each kind of hit does to it ("blown", "down", "burn", ...), and
 * something about each kind of hit. */
struct VictimRow;
struct HitKind {
    u8 pad00[0x14];
    f32 dropChance;                                     /* 0x14: per cent: he loses his gadget */
};
VictimRow *findDamageReceiver(const void *victim);
const u128 *DamageReceiver_getReaction(VictimRow *row, const Hit *hit);
HitKind *findHitKind(u128 kind);

PlayerState *PlayerSwimming_create(PlayerCostume *costume, bool hurt, f32);         /* swimming, hurt */
PlayerState *PlayerHangerState_create(PlayerBody *body, bool hurt);                    /* "Hanger", hurt */

void Mover_reset(Mover *mover);
f32 easeOut(f32 part);
f32 easeBump(f32 part);

void PlayerBody_stopBlinking(PlayerBody *self);
void PlayerBody_updateMusic(PlayerBody *self);
void PlayerBody_lookAt(PlayerBody *self, Vec point);
PlayerState *playerState_createLanded(PlayerBody *body);
}

/* The two words of a pointer to a step, the first step of "LightDamage" and the tables of two classes. */
struct StepWords {
    s32 code, unknown_04;
};
extern const StepWords LIGHT_BEGIN asm("D_00710590");
extern const StepWords HEAVY_BEGIN asm("D_007105B0");
extern const u128 LIGHT_DAMAGE asm("D_00710580");                   /* "LightDamage" */
extern const u128 HEAVY_DAMAGE asm("D_007105A0");                   /* "HeavyDamage" */
extern "C" const char PlayerLightDamage_methods[] asm("_ZTV17PlayerLightDamage");
extern "C" const char PlayerHeavyDamage_methods[] asm("_ZTV17PlayerHeavyDamage");

/* Faces (PlayerFace_setMood). */
enum { MOOD_NORMAL = 1, MOOD_HURT = 9, MOOD_THROWN = 11 };

/* The smaller and the greater of two numbers, and a number without its sign. matching device: each is one instruction of the EE. */
static inline f32 lesser(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
static inline f32 greater(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 absolute(f32 v)
{
    f32 r;
    /* matching device: an instruction that the compiler does not move. */
    asm("abs.s %0,%1" : "=f"(r) : "f"(v));
    return r;
}

/* Sets a timer of the body to 0.3 seconds and stays in the state. */
extern "C" PlayerState *PlayerHeavyDamage_stay(PlayerHeavyDamage *self)
{
    self->body->unknown_914 = 0.3f;
    return 0;
}

/*
 * "Die"
 */

/* The controls are gone, the picture flashes, he falls. What is special follows in start. */
PlayerState *PlayerDie::begin()
{
    PlayerBody *body = this->body;
    body->stateFlags = STATE_NO_CATCH | STATE_NO_GADGET | STATE_KEEPS_GADGET | STATE_NO_HOLD | STATE_KEEPS_LANDING | STATE_NO_FALL
        | STATE_NO_LEDGE | STATE_NO_TOUCH;
    if (player_getCostume()) {
        body->musicRequest = 1;
        PlayerBody_updateMusic(body);
    }
    PlayerBody_setControlled(body, true, 0);
    body->lookParts = 0;
    body->action = ACTION_DIE;
    PlayerBody_stopBlinking(body);
    body->model->node->shadowOwner = 0;
    playOnce(body, playerMotion_makeWhole(motion), 0, 1.0f);
    PlayerFace_setMood(&body->face, MOOD_HURT);
    if (voice != -1)
        PlayerEffects_sayWithEcho(&body->effects, voice, 3, 0.2f);
    screenGhost_start(0.2f, 0.5f);
    screenGhost_setRandomScale(1.03f, 1.05f);
    cameraPunch_start(0.3f, -5.0f, 5.0f);
    start();
    step = &PlayerDie::wait;
    return PlayerState_updateAll(this);
}

PlayerDie::~PlayerDie()
{
    PlayerBody *body = this->body;
    PlayerBody_setControlled(body, false, 0);
    PlayerEffects_stopLoop(&body->effects, 0);
}

/* He lies there until the stage has been started again. */
PlayerState *PlayerDie::wait()
{
    act();
#ifndef VERSION_SCPS_15096
    if (costumeMenu_isOpen())
        costumeMenu_cancel();
#endif
    s32 how[] = { 0, 1, 1 };                /* by DieCause */
    stageCommand_killPlayer(how[cause]);
    return 0;
}

/*
 * A hit
 */

/* Whether a hit of this object counts: not while he blinks, still reacts to another hit (STATE_NO_HOLD), stands still after it, is dead or not
 * controlled by the player; and not if he himself or his own car is the source. */
extern "C" s32 PlayerBody_canBeHit(PlayerBody *self, Entity *source)
{
    /* matching device: in this register, of which the compiler does not know that it is only ever 0 or 1. */
    register u8 blocked asm("s2") = self->untouchableFrames > 0
        || (self->stateFlags & STATE_NO_HOLD)
        || self->hitStopFrames > 0
        || isPlayer(source) != 0
        || (rcCar_getCar() != 0 && source == rcCar_getCar())
        || self->controlled != 0
        || (self->action ^ ACTION_DIE) == 0;
    return !blocked;
}

/* Writes a hit down. The direction is that of the hit; without one it is the way from him to the source. False if the hit does not count or
 * he has not reacted to the last one yet. */
extern "C" s32 PlayerBody_takeHit(PlayerBody *self, Entity *source, const Hit *hit)
{
    HitRecord *last = &self->lastHit;
    /* matching device: the answer is in t6 on each way out. */
    register s32 counts asm("t6") = false;
    if ((self->lastHit.answer ^ 1) == 0)
        return counts;
    self->lastHit.hit = *hit;
    s32 possible = PlayerBody_canBeHit(self, source);
    counts = false;
    if (!possible)
        return counts;
    last->source = source;
    if (!source) {
        Vec zero = __builtin_mips5900_vsub(15, vecUnit, vecUnit, vecUnit);
        self->lastHit.direction = __builtin_mips5900_vsub(15, zero, *(Vec *)&self->mover.facing, zero);
    } else {
        /* matching device: the registers of the vectors, up to the end of this block. */
        register Vec direction asm("vf5") = *(const Vec *)&hit->direction;
        register Vec square asm("vf4") = dotVec(direction, direction);
        Vec *result;
        register Vec position asm("vf6") = (Vec)self->position();
        register f32 factor asm("t4") = -0.1f;
        register Vec factors asm("vf2");
        /* matching device: the address of the result is calculated between the factor and the load of facing. */
        asm("qmtc2 %2,%0\n\taddiu %1,%3,%4"
            : "=j"(factors), "=r"(result)
            : "r"(factor), "r"(self), "i"(0x3C0));      /* offset of lastHit.direction */
        Vec facing = *(Vec *)&self->mover.facing;
        register Vec back asm("vf3") = __builtin_mips5900_vmulbc(15, facing, factors, 1, facing);
        Vec from = __builtin_mips5900_vadd(15, position, back, position);
        register Vec normal asm("vf1");
        if (__builtin_sqrtf(getX(square)) != 0.0f) {
            asm("" : "+j"(square) : "j"(direction));
            f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vecUnit, 8, square, 1));
            normal = __builtin_mips5900_vmulf(15, direction, inverse, direction);
        } else {
            Vec there = *(const Vec *)&source->position;
            Vec way = __builtin_mips5900_vsub(15, there, from, from);
            Vec flat = (Vec)withY((u128)way, 0.0f);
            f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vecUnit, 8, dotVec(flat, flat), 1));
            normal = __builtin_mips5900_vmulf(15, flat, inverse, flat);
        }
        *result = normal;
    }
    last->answer = 1;
    counts = true;
    return counts;
}

/* PlayerEntity::onHit: the costume may give another answer (answerHit). If the ground hurts him he is hit by that. */
extern "C" s32 PlayerCostumeState_onHit(PlayerCostumeState *self, Entity *source, s32 shape, const Hit *hit)
{
    PlayerBody *body = self->body;
    if (PlayerBody_takeHit(body, source, hit)) {
        s32 answer = 0;
        if ((u8)self->answerHit(source, shape, hit, &answer))
            body->lastHit.answer = answer;
    }
    if (GroundContact_getHarm(&body->ground)) {
        if (body->air != AIR_DRESS && (body->action ^ ACTION_DIE) != 0) {
            static const ShortName SPRING_DAMAGE = { "SpringDamage" };
            if (!sameName(self->inner->name, SPRING_DAMAGE))
                body->lastHit.answer = 1;
        }
    }
    return body->lastHit.answer;
}

/* What the hit makes a sound like (PlayerEffects_playHurt): 1 fire, 2 hot water, 3 ice, 0 a blow. */
enum HurtEffect { HURT_BLOW = 0, HURT_FIRE = 1, HURT_HOT_WATER = 2, HURT_ICE = 3 };

/* The names of kinds of hits and of what they do, and of the victim, as in the tables that findDamageReceiver and findHitKind read. */
struct LongName { u128 low, high; };
extern const LongName PLAYER_NAME asm("D_007104C0");                /* "player" */
extern const u128 BLOWN asm("D_007104E0");                          /* "blown" */
extern const u128 ZERO_DAMAGE asm("D_007104F0");                    /* "ZeroDamage" */
extern const StepWords ZERO_BEGIN asm("PlayerZeroDamage_Step_Begin");
extern const u128 DOWN asm("D_00710510");                           /* "down" */
extern const u128 BLOWN_TOO asm("D_00710520");                      /* "blown" */
extern const u128 MAIN_PLAYER asm("D_00710530");                    /* "main_player" */
extern const u128 BLAZE asm("D_00710540");                          /* "blaze" */
extern const u128 BURN asm("D_00710550");                           /* "burn" */
extern "C" const char PlayerZeroDamage_methods[] asm("_ZTV16PlayerZeroDamage");

/* new PlayerZeroDamage(body, costumed), written out. */
static inline PlayerState *createZeroDamage(PlayerBody *body, bool costumed)
{
    PlayerZeroDamage *state = (PlayerZeroDamage *)operator new(sizeof(PlayerZeroDamage));
    state->name = ZERO_DAMAGE;
    state->body = body;
    *(const void **)state = PlayerZeroDamage_methods + 8;
    __builtin_memcpy(&state->step, &ZERO_BEGIN, 8);
    state->inner = 0;
    (bool &)state->isTop = false;
    (bool &)state->wantsTop = false;
    (bool &)state->innerChanged = false;
    state->costumed = costumed;
    return state;
}

/* A Hit as numbers. */
struct PlainHit {
    u128 direction, position;
    f32 power;
    u128 kind;
    u64 serial;
};

/* matching device: these three keep their sums in other registers than the functions in vectors.h. */
static inline u128 directionOf(Vec v)
{
    register Vec d asm("vf2") = dotVec(v, v);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vecUnit, 8, d, 1));
    Vec n = __builtin_mips5900_vmulf(15, v, inverse, d);
    asm("" : : "j"(v));
    return (u128)n;
}
static inline u128 scaled(Vec v, f32 factor)
{
    Vec f = __builtin_mips5900_vpromotef(factor);
    f = __builtin_mips5900_vmulbc(15, v, f, 1, f);
    return (u128)f;
}
static inline u128 sumOf(Vec a, Vec b) { return (u128)__builtin_mips5900_vadd(15, a, b, a); }

/*
 * What follows the hit that was written down, called by the costumes once per frame; 0: nothing. Everything that holds the player in its way
 * comes first: ground that hurts, water, a bar on which he climbs. Then the power of the hit decides, and what the table of hits says about its
 * kind ("blown" and "down" are always strong). At last the energy goes down, he may lose his gadget, and the hit is seen and heard.
 */
extern "C" PlayerState *PlayerCostumeState_reactToHit(PlayerCostumeState *self)
{
    PlainHit empty;
    PlayerBody *body = self->body;
    if ((body->lastHit.answer ^ 1) != 0)
        return 0;
    Entity *source = body->lastHit.source;
    if ((body->stateFlags & STATE_NO_HOLD) || body->hitStopFrames > 0 || body->controlled || (body->action ^ ACTION_DIE) == 0) {
        u64 serial = D_006A2F28++;
        empty.direction = 0;
        empty.position = 0;
        empty.power = 0.0f;
        empty.kind = 0;
        empty.serial = serial;
        body->lastHit.answer = 0;
        /* matching device: the empty vectors are written before the hit is copied. */
        asm("" : "=r"(body) : "0"(body), "m"(empty.direction), "m"(empty.position), "m"(empty.kind));
        body->lastHit.source = 0;
        *(PlainHit *)&body->lastHit.hit = empty;
        return 0;
    }

    LongName victim = PLAYER_NAME;
    Hit *hit = &body->lastHit.hit;
    u128 reaction = *DamageReceiver_getReaction(findDamageReceiver(&victim), hit);
    if (sameName(reaction, BLOWN)) {
        /* He is moved 3 units on at once. */
        u128 position = body->position();
        u128 direction = directionOf(*(Vec *)&hit->direction);
        /* matching device: the distance, then the height, are loaded before the vectors. */
        f32 distance = 3.0f;
        asm("" : : "r"(distance));
        f32 zero = 0.0f;
        register f32 ground asm("$f12") = zero;
        asm("" : : "f"(ground));
        u128 way = scaled((Vec)direction, distance);
        u128 point = sumOf((Vec)position, (Vec)way);
        u128 flat = Vector_withHeight(point, ground);
        body->mover.position.flat.start = body->mover.position.flat.end = body->mover.position.flat.value = flat;
        body->mover.position.flat.time = body->mover.position.flat.duration = zero;
        f32 y = getY(point);
        body->mover.position.height.start = body->mover.position.height.end = body->mover.position.height.value = y;
        body->mover.position.height.time = body->mover.position.height.duration = zero;
    }

    HitKind *about = findHitKind(body->lastHit.hit.kind);
    f32 power = body->lastHit.hit.power;
    f32 strength = 1.0f;
    /* matching device: the name stays in s3. */
    register u128 held asm("s3") = reaction;
    asm("" : "=r"(reaction) : "0"(held));
    PlayerState *next = 0;
    if (GroundContact_getHarm(&body->ground)) {
        next = PlayerSpringDamage_create(body);
        *(u128 *)&body->lastHit.direction = body->mover.facing;
    } else if (*(u8 *)&body->swimming) {
        next = PlayerSwimming_create(body->costume, true, -1.0f);
    } else if ((s32)body->action == ACTION_CLIMB && power < 20.0f) {
        next = PlayerHangerState_create(body, true);
    } else if (power == 0.0f) {
        if ((s32)body->action != ACTION_HURT_IN_AIR) {
            if ((s32)body->action != ACTION_HELD) {
                bool costumed = player_getCostume() != 0;
                if (costumed || dot(*(Vec *)&body->mover.facing, (Vec)PlayerBody_getHitDirection(body)) > 0.0f)
                    next = createZeroDamage(body, costumed);
                else
                    next = PlayerSlipDown_create(body, true);
            }
        }
        power = 0.0f;
    } else if (power >= 20.0f || sameName(reaction, DOWN) || sameName(reaction, BLOWN_TOO)) {
        next = PlayerHeavyDamage_create(body, *hit, false);
    } else {
        if (PlayerBody_isInAir(body) || (s32)body->action == ACTION_HANG) {
            strength = 0.75f;
            next = PlayerHeavyDamage_create(body, *hit, true);
        } else {
            strength = 0.75f;
            next = PlayerLightDamage_create(body);
        }
    }

    if (next && power > 0.0f) {
        if (source)
            PlayerBody_lookAt(body, (Vec)sumOf(*(Vec *)&source->position, (Vec)makeVecHighFirst(0.0f, 8.0f, 0.0f, 0.0f)));
        PlayerState *instead = PlayerCostumeState_takeEnergy(self, power);
        if (instead) {
            PlayerState *old = next;
            next = instead;
            delete old;
        } else if (!(body->stageFlags & 0x80) && randomUpTo(100.0f) < about->dropChance) {
            MainPlayerInterface *player = (MainPlayerInterface *)getPlayer()->query(MAIN_PLAYER);
            player->loseGadget();
        }

        s32 harm = GroundContact_getHarm(&body->ground);
        /* matching device: one expression, with 3 loaded before it is compared. */
        s32 kind;
        kind = harm == HARM_LAVA ? HURT_FIRE
            : (sameName(hit->kind, BLAZE) || sameName(reaction, BURN)) ? HURT_FIRE
            : (kind = 3, harm == HARM_HOT_WATER) ? HURT_HOT_WATER
            : harm == HARM_ICE_WATER ? kind : HURT_BLOW;
        PlayerEffects_playHurt(&body->effects, kind, *(u128 *)&hit->direction, strength);
        self->body->unknown_914 = 0.3f;
    }
    return next;
}

/* Horizontal and of length 1, from him to where the hit came from: against its direction; if it has none, to the source; without a source the way
 * he looks from behind. */
extern "C" u128 PlayerBody_getHitDirection(PlayerBody *self)
{
    Vec zero = __builtin_mips5900_vsub(15, vecUnit, vecUnit, vecUnit);
    Entity *source = self->lastHit.source;
    Vec direction = subtract(zero, *(Vec *)&self->mover.facing);
    if (source) {
        Vec hit = normalized((Vec)withY(*(u128 *)&self->lastHit.hit.direction, 0.0f));
        direction = subtract(zero, hit);
        if (length(hit) == 0.0f) {
            Vec way = subtract(*(Vec *)&source->position, (Vec)self->position());
            direction = normalized((Vec)withY((u128)way, 0.0f));
        }
    }
    return (u128)direction;
}

/*
 * The makers of the states
 */

typedef PlayerState *(PlayerSlipDown::*SlipStep)();
extern const SlipStep SLIP_BEGIN asm("D_007105E0");                 /* &PlayerSlipDown::begin */

inline PlayerSlipDown::PlayerSlipDown(PlayerBody *body, bool byHit)
    : PlayerState(((const ShortName){ "SlipDown" }), body), step(SLIP_BEGIN), byHit(byHit)
{
}

inline PlayerHolding::PlayerHolding(PlayerBody *body, s32 kind, s32 needed)
    : PlayerState(((const ShortName){ "Holding" }), body), step(&PlayerHolding::begin), needed(needed), shakes(0), passed(0), kind(kind)
{
}

inline PlayerPressedDamage::PlayerPressedDamage(PlayerBody *body, u8 fromHigh, s32 lieFrames)
    : PlayerState(((const ShortName){ "PressedDamage" }), body), step(&PlayerPressedDamage::begin), fromHigh(fromHigh), lieFrames(lieFrames)
{
}

/* new PlayerLightDamage(body), written out: the executable stores the fields in another order than the constructors of the other states. */
extern "C" PlayerState *PlayerLightDamage_create(PlayerBody *body)
{
    PlayerLightDamage *state = (PlayerLightDamage *)operator new(sizeof(PlayerLightDamage));
    (bool &)state->isTop = false;
    (bool &)state->wantsTop = false;
    (bool &)state->innerChanged = false;
    state->name = LIGHT_DAMAGE;
    *(const void **)state = PlayerLightDamage_methods + 8;
    /* matching device: the first word of the step, then the flag, then the second word, in these registers. */
    register s32 code asm("t3") = LIGHT_BEGIN.code;
    register const StepWords *begin asm("t4") = &LIGHT_BEGIN;
    register bool lying asm("t5") = body->lying;
    asm("" : "+r"(lying));
    s32 rest = begin->unknown_04;
    ((StepWords *)&state->step)->code = code;
    ((StepWords *)&state->step)->unknown_04 = rest;
    (s32 &)state->inner = 0;
    state->body = body;
    state->lying = lying;
    return state;
}

/* A number of seconds as updates of the game. */
static inline void setSeconds(s32 *frames, f32 seconds)
{
    f32 count = (s32)(seconds * game_pictureRate) + 0.499999f;
    *frames = (s32)(count * game_pictureRate * 0.0166666657f);
}

/* The same for new PlayerHeavyDamage(body, hit, weak). He lies there for half a second, after a weak hit 0.2. */
static inline void construct(PlayerHeavyDamage *self, PlayerBody *body, const Hit *hit, bool weak)
{
    self->isTop = false;
    self->wantsTop = false;
    self->innerChanged = false;
    *(const void **)self = PlayerHeavyDamage_methods + 8;
    self->name = HEAVY_DAMAGE;
    self->inner = 0;
    self->body = body;
    self->power = hit->power;
    ((StepWords *)&self->step)->code = HEAVY_BEGIN.code;
    ((StepWords *)&self->step)->unknown_04 = HEAVY_BEGIN.unknown_04;
    self->direction = *(const u128 *)&hit->direction;
    self->lieFrames = 0;
    self->weak = weak;
    setSeconds(&self->lieFrames, weak ? 0.2f : 0.5f);
}

extern "C" PlayerState *PlayerHeavyDamage_create(PlayerBody *body, const Hit &hit, bool weak)
{
    PlayerHeavyDamage *state = (PlayerHeavyDamage *)operator new(sizeof(PlayerHeavyDamage));
    construct(state, body, &hit, weak);
    return state;
}

extern "C" PlayerState *PlayerSlipDown_create(PlayerBody *body, bool byHit)
{
    return new PlayerSlipDown(body, byHit);
}

extern "C" PlayerState *PlayerHolding_create(PlayerBody *body, s32 kind, s32 needed)
{
    return new PlayerHolding(body, kind, needed);
}

extern "C" PlayerState *PlayerPressedDamage_create(PlayerBody *body, u8 fromHigh, s32 lieFrames)
{
    return new PlayerPressedDamage(body, fromHigh, lieFrames);
}

/* He leaves the ground. With the Sky Flyer he glides until he lands. */
extern "C" void PlayerBody_leaveGround(PlayerBody *self, PlayerAir air)
{
    self->air = air;
    self->stepPhase = 0;
    if (self->gliding == 0) {
        self->gliding = air == AIR_FLYER;
        self->takeOffPosition = self->position();
        self->takeOffFacing = self->mover.facing;
    }
    self->fallPosition = self->position();
}

/*
 * "LightDamage"
 */

/* He is turned to what hit him and pushed 11 units away from it. */
PlayerState *PlayerLightDamage::begin()
{
    PlayerBody *body = this->body;
    body->stateFlags = STATE_NO_GADGET | STATE_NO_HOLD | STATE_KEEPS_LANDING;
    body->action = ACTION_HURT;
    PlayerBody_closeGadgetSelect(body);
    *(u8 *)&body->lying = lying;
    u128 direction = PlayerBody_getHitDirection(body);
    Heading_turnTo(&body->mover.facing, direction, 31.415922f);
    PlayerBody_startPush(body, direction, easeInOutEarly, -11.0f, 0.5f);
    playOnce(body, playerMotion_makeWhole(lying ? "dmg_s_crush" : "dmg_s_smalls"), 5, 1.4f);
    PlayerFace_setMood(&body->face, MOOD_HURT);
    PlayerBody_startHitStop(body, 4);
    step = &PlayerLightDamage::recover;
    return PlayerState_updateAll(this);
}

/* From frame 36 of the motion on he can do something else. */
PlayerState *PlayerLightDamage::recover()
{
    PlayerBody *body = this->body;
    s32 allowed = !lying ? REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_JUMP | REQUEST_LIE
        : REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_JUMP | REQUEST_LIE | REQUEST_LIE_AGAIN;
    return playerState_createFromInput(body, StateRequest(allowed, 36.0f, 6));
}

/*
 * "HeavyDamage"
 */

/* matching device: the numbers that the executable has at this place, those of the two destructors: how long nothing can hurt him. */
extern const f32 playerHeavyDamageSafeSeconds = 1.5f, playerHeavyDamageSafeSeconds2 = 1.5f;

/* The way he is moved in this frame although he does not walk. */
static inline void glide(PlayerBody *body, f32 part)
{
    f32 rise = body->mover.velocity.height.value;
    Vec way = (Vec)Vector_withHeight(body->mover.velocity.flat.value, rise);
    way = scale(way, body->frameTime);
    way = scale(way, part);
    way = (Vec)Vector_withHeight((u128)way, 0.0f);
    Vec before = *(Vec *)&body->carriedBy;
    *(Vec *)&body->carriedBy = add(before, way);
}

/* Up and away from what hit him: with 130, in the air with up to 150 if he was going up, with 114 while he bends his knees for a jump. The motions
 * go by where the hit comes from: "f" from the front, "b" from behind; with a costume (but not the monkey) always "f". */
PlayerState *PlayerHeavyDamage::begin()
{
    PlayerBody *body = this->body;
    f32 rise = 130.0f;
    body->stateFlags = STATE_NO_GADGET | STATE_NO_HOLD | STATE_KEEPS_LANDING;
    body->action = ACTION_HURT;
    PlayerBody_closeGadgetSelect(body);
    body->leanFrames = 0;
    u128 direction = PlayerBody_getHitDirection(body);
    f32 front = dot(*(Vec *)&body->mover.facing, (Vec)direction);
    f32 stopFrames = Random_float(&gameRandom, 3.0f, 5.0f);
    if (body->air != AIR_NONE) {
        f32 speed = body->mover.velocity.height.value;
        if (body->air == AIR_TAKE_OFF) {
            rise = 114.0f;
            stopFrames *= 0.5f;
        } else {
            stopFrames *= 0.2f;
            rise = lesser(greater(speed + 120.0f, rise), 150.0f);
        }
    }
    PlayerBody_startHitStop(body, (s32)stopFrames);
    f32 rate = 0.8f - lesser(body->ground.distance * 0.0285714269f, 0.4f);
    f32 distance;
    ClipSpace up, down, upFromBehind, downFromBehind;
    if (front > 0.0f || (player_getCostume() != 0 && player_getCostume() != COSTUME_MONKEY)) {
        playerMotion_makeWholeInto(&up, "dmg_s_midf1");
        playerMotion_makeWholeInto(&down, "dmg_s_midf2");
        MotionPlayer *player = play(body, up, 5, 1.0f);
        started(player)->once = true;
        player = MotionPlayer_queueMotion(player, down, 1, rate);
        started(player)->once = true;
        Heading_turnTo(&body->mover.facing, direction, 10.4719734f);
        fromBehind = false;
        distance = (absolute(front) * 0.25f + 1.0f) * -30.0f;
    } else {
        playerMotion_makeWholeInto(&upFromBehind, "dmg_s_midb1");
        playerMotion_makeWholeInto(&downFromBehind, "dmg_s_midb2");
        MotionPlayer *player = play(body, upFromBehind, 5, 1.0f);
        started(player)->once = true;
        player = MotionPlayer_queueMotion(player, downFromBehind, 1, rate);
        started(player)->once = true;
        f32 most = Random_float(&gameRandom, -20.0f, -30.0f);
        fromBehind = true;
        distance = most * (absolute(front) * 0.5f + 1.0f);
    }
    PlayerBody_startPush(body, direction, easeOut, distance, 0.8f);
    body->setRiseSpeed(rise);
    PlayerFace_setMood(&body->face, MOOD_HURT);
    body->lookParts = 0;
    body->air = AIR_THROWN;
    step = &PlayerHeavyDamage::fly;
    return PlayerState_updateAll(this);
}

/* Through the air until he comes down. */
PlayerState *PlayerHeavyDamage::fly()
{
    Frame frame;
    PlayerBody *body = this->body;
    if (!body->air) {
        step = &PlayerHeavyDamage::land;
        return PlayerState_updateAll(this);
    }
    if (body->hitStopFrames <= 0) {
        PlayerBody_moveInAir(body);
        body->setRiseSpeed(body->mover.velocity.height.value + -3.0f);
    }
    glide(this->body, 1.1f);
    return PlayerHeavyDamage_stay(this);
}

/* On his back: a small jump follows. On his face: "PressedDamage" goes on. */
PlayerState *PlayerHeavyDamage::land()
{
    PlayerBody *body = this->body;
    f32 zero = 0.0f;
    body->mover.unknown_118.start = body->mover.unknown_118.end = body->mover.unknown_118.value = zero;
    body->mover.unknown_118.time = body->mover.unknown_118.duration = zero;
    PlayerFace_setMood(&body->face, MOOD_HURT);
    PlayerEffects_playSoundAtBody(&body->effects, "COM2_Landing_M");
    PlayerEffects_makeStep(&body->effects, STEP_SHOCK);
    cameras_shake(0.2f, 2.0f, 0.4f, zero);
    if (fromBehind)
        return PlayerPressedDamage_create(body, false, lieFrames);
    MotionClip clip = playerMotion_makeWhole("dmg_s_midf3");
    f32 rate = Random_float(&gameRandom, 1.0f, 1.5f);
    if (weak)
        rate += 1.1f;
    MotionPlayer *player = play(body, clip, 0, rate);
    u128 velocity = withY(body->mover.velocity.flat.value, body->mover.velocity.height.value);
    Vec half = scale((Vec)velocity, 0.5f);
    velocity = withY((u128)half, 50.0f);
    started(player)->once = true;
    setVelocity(body, velocity);
    body->air = AIR_BOUNCE;
    step = &PlayerHeavyDamage::bounce;
    return PlayerState_updateAll(this);
}

PlayerState *PlayerHeavyDamage::bounce()
{
    Frame frame;
    PlayerBody *body = this->body;
    glide(body, 1.0f);
    if (!body->air) {
        step = &PlayerHeavyDamage::stop;
        return PlayerState_updateAll(this);
    }
    f32 most = 359.63998f;
    body->setRiseSpeed(lesser(greater(body->mover.velocity.height.value + -5.0f, -most), most));
    return PlayerHeavyDamage_stay(this);
}

/* He slides on until the ground stops him. */
PlayerState *PlayerHeavyDamage::stop()
{
    PlayerBody *body = this->body;
    body->setRiseSpeed(0.0f);
    Mover_reset(&body->mover);
    PlayerBody_startSlide(body, -117.0f);
    step = &PlayerHeavyDamage::lie;
    return PlayerState_updateAll(this);
}

PlayerState *PlayerHeavyDamage::lie()
{
    if (--lieFrames == 0) {
        step = &PlayerHeavyDamage::getUp;
        return PlayerState_updateAll(this);
    }
    return PlayerHeavyDamage_stay(this);
}

PlayerState *PlayerHeavyDamage::getUp()
{
    playOnce(body, playerMotion_makeWhole("dmg_s_springup"), 0, 1.0f);
    step = &PlayerHeavyDamage::recover;
    return PlayerState_updateAll(this);
}

/* From frame 25 of getting up on he can do something else. */
PlayerState *PlayerHeavyDamage::recover()
{
    /* matching device: the next state is in t7 on both ways. */
    register PlayerState *next asm("t7");
    PlayerState *wanted = playerState_createFromInput(body, StateRequest(REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_AIM | REQUEST_JUMP
        | REQUEST_LIE, 25.0f, 4));
    asm volatile("" : : : "t6");
    next = wanted;
    if (!wanted)
        next = PlayerHeavyDamage_stay(this);
    asm("" : "+r"(next));
    return next;
}

/*
 * "ZeroDamage"
 */

/* Up, with half of the speed he had; with a costume three quarters of it. */
PlayerState *PlayerZeroDamage::begin()
{
    PlayerBody *body = this->body;
    body->stateFlags = STATE_NO_GADGET | STATE_KEEPS_LANDING;
    body->action = ACTION_HURT_IN_AIR;
    PlayerBody_closeGadgetSelect(body);
    body->lookParts = 3;
    body->lookSpeed = 1.0f;
    body->lookHoldTime = 0.4f;
    f32 kept = 0.5f;
    f32 rise = 72.0f;
    if (costumed) {
        kept = 0.75f;
        rise = 64.0f;
    }
    u128 velocity = withY(body->mover.velocity.flat.value, body->mover.velocity.height.value);
    Vec sum = add(scale(*(Vec *)&body->mover.facing, -0.3f), scale((Vec)velocity, kept));
    setVelocity(body, withY((u128)sum, rise));
    PlayerBody_leaveGround(body, AIR_HURT);
    f32 end = costumed ? 8.0f : 10.0f;
    f32 rate = 1.0f;
    playOnce(body, playerMotion_make("dmg_s_zero", MotionPart(rate, 0.0f, end)), 2, rate);
    if (!costumed) {
        PlayerFace_setMood(&body->face, MOOD_THROWN);
        PlayerEffects_say(&body->effects, 23);
    }
    step = &PlayerZeroDamage::fly;
    return PlayerState_updateAll(this);
}

PlayerState *PlayerZeroDamage::fly()
{
    PlayerBody *body = this->body;
    if (!body->air) {
        step = &PlayerZeroDamage::land;
        return PlayerState_updateAll(this);
    }
    PlayerBody_moveInAir(body);
    return 0;
}

PlayerState *PlayerZeroDamage::land()
{
    PlayerBody *body = this->body;
    setVelocity(body, 0);
    ClipSpace onFeet;
    if (costumed) {
        const char *motion = PlayerBody_getMotionName(body, "jp1_?_land", -1);
        playerMotion_makeInto(&onFeet, motion, MotionPart(1.0f, 1.0f, 18.0f));
        playOnce(body, onFeet, 1, 2.0f);
    } else {
        ClipSpace fallen;
        playerMotion_makeInto(&fallen, "dmg_s_zero", MotionPart(1.0f, 12.0f));
        playOnce(body, fallen, 0, 1.0f);
        PlayerEffects_playSound(&body->effects, "COM2_Landing_M");
    }
    PlayerEffects_makeStep(&body->effects, STEP_LAND);
    cameras_shake(0.1f, 1.0f, 0.3f, 0.0f);
    step = &PlayerZeroDamage::recover;
    return PlayerState_updateAll(this);
}

/* If the stick is used, the motion runs twice as fast from frame 30 on. */
PlayerState *PlayerZeroDamage::recover()
{
    PlayerBody *body = this->body;
    if (PlayerBody_isMotionOver(body))
        return PlayerStand_create(body, 8);
    if (PlayerBody_getMotionFrame(body) >= 30.0f && PlayerBody_hasInput(body, INPUT_MOVE))
        playing(body)->speed = 2.0f;
    return 0;
}

/*
 * "SlipDown"
 */

/* Up, with 80 % of the speed he had. */
PlayerState *PlayerSlipDown::begin()
{
    PlayerBody *body = this->body;
    body->stateFlags = STATE_NO_GADGET | STATE_KEEPS_LANDING;
    if (byHit)
        body->action = ACTION_HURT_IN_AIR;
    else
        body->action = ACTION_SLIP_DOWN;
    PlayerBody_closeGadgetSelect(body);
    body->stepPhase = 1;
    Vec push = scale(*(Vec *)&body->mover.facing, 0.4f);
    Vec kept = scale((Vec)withY(body->mover.velocity.flat.value, body->mover.velocity.height.value), 0.8f);
    Vec sum = add(push, kept);
    setVelocity(body, withY((u128)sum, 90.0f));
    PlayerBody_leaveGround(body, AIR_HURT);
    playOnce(body, playerMotion_makeWhole("dmg_s_slip"), 2, 1.0f);
    if (!byHit)
        body->effects.slideTime = 3.0f;
    PlayerEffects_say(&body->effects, 23);
    PlayerFace_setMood(&body->face, MOOD_THROWN);
    step = &PlayerSlipDown::fly;
    return PlayerState_updateAll(this);
}

PlayerState *PlayerSlipDown::fly()
{
    PlayerBody *body = this->body;
    PlayerBody_moveInAir(body);
    if (!body->air) {
        step = &PlayerSlipDown::land;
        return PlayerState_updateAll(this);
    }
    return 0;
}

PlayerState *PlayerSlipDown::land()
{
    Frame frame;
    PlayerBody *body = this->body;
    setVelocity(body, 0);
    PlayerEffects_makeStep(&body->effects, byHit ? STEP_LAND : STEP_SHOCK);
    PlayerEffects_playSound(&body->effects, "COM2_Landing_M");
    cameras_shake(0.3f, 2.0f, 1.0f, 0.0f);
    step = &PlayerSlipDown::slide;
    return PlayerState_updateAll(this);
}

/* The length of a vector and the same vector with length 1. matching device: each keeps its sums in one variable. */
static inline f32 lengthOf(u128 v)
{
    Vec d = (Vec)v;
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(getX((u128)d));
}
static inline Vec normalizedOf(u128 v)
{
    Vec r, t = (Vec)v;
    r = __builtin_mips5900_vmul(15, t, t, t);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    r = __builtin_mips5900_vmulf(15, t, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vecUnit, 8, r, 1)), r);
    return r;
}

/* Down the slope: 120 times its tilt, at least 60 units per second. */
PlayerState *PlayerSlipDown::slide()
{
    Frame frame;
    PlayerBody *body = this->body;
    if (!(body->ground.attribute & 2)) {
        step = &PlayerSlipDown::stop;
        return PlayerState_updateAll(this);
    }
    u128 normal = body->ground.normal;
    Vec up = upAxis();
    Vec side = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula((Vec)normal, up), up, (Vec)normal);
    Heading_turnTo(&body->mover.facing, makeVec(getZ(side), 0.0f, getX(side), 0.0f), 12.566369f);
    Vec along = scale((Vec)normal, 120.0f);
    u128 velocity = withY((u128)along, 0.0f);
    if (lengthOf(velocity) < 60.0f) {
        Vec slowest = scale(normalizedOf(velocity), 60.0f);
        velocity = (u128)slowest;
    }
    f32 rise = -getY((Vec)normal) * 60.0f;
    body->setFlatSpeed(withY(velocity, 0.0f));
    body->setRiseSpeed(rise);
    return 0;
}

PlayerState *PlayerSlipDown::stop()
{
    PlayerBody *body = this->body;
    body->setRiseSpeed(0.0f);
    PlayerBody_startSlide(body, -624.0f);
    playOnce(body, playerMotion_makeWhole("dmg_s_crushup"), 2, 1.0f);
    step = &PlayerSlipDown::recover;
    return PlayerState_updateAll(this);
}

PlayerState *PlayerSlipDown::recover()
{
    return playerState_createFromInput(body, StateRequest(REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_AIM | REQUEST_JUMP | REQUEST_LIE,
        24.0f, 8));
}

/*
 * "Die" without energy
 */

/* A whole number of frames of 1/60 second as updates of the game. */
static inline s32 updatesOfCount(s16 frames)
{
    return (s32)(((f32)frames + 0.499999f) * game_pictureRate * 0.016666666f);
}

/* Up once more. He is dizzy after 78 frames; his body hits the ground after 67 (Kei) or 60 (Yumi). */
void PlayerDieNoEnergy::start()
{
    PlayerBody *body = this->body;
    setVelocity(body, makeVec(0.0f, 50.0f, 0.0f, 0.0f));
    rises = true;
    body->air = AIR_THROWN;
    PlayerEffects_playSoundAtBody(&body->effects, "COM2_PC_Damage_Electric");
    dizzyFrames = updatesOf(78.49999f);
    s32 frames = 60;
    if (!player_getCharacter())
        frames = 67;
    landFrames = updatesOfCount(frames);
}

void PlayerDieNoEnergy::act()
{
    PlayerBody *body = this->body;
    PlayerBody_slowDown(body, 0.9f);
    if (--dizzyFrames == 0) {
        PlayerEffects_startLoop(&body->effects, "COM2_Saru_PiyoPiyo", 0);
        PlayerEffects_say(&body->effects, Random_int(&gameRandom, 0, 2) ? VOICE_LINE(36) : VOICE_LINE(37));
    }
    if (GroundContact_isInWater(&body->ground) && !sinks) {
        playOnce(body, playerMotion_makeWhole("dmg_s_drown"), 0, 1.0f);
        PlayerEffects_playSplash(&body->effects);
        sinks = true;
    }
    if (sinks) {
        f32 speed = body->ground.liquidHeight > body->mover.position.height.value ? 6.0f : 0.0f;
        body->setRiseSpeed(speed);
        return;
    }
    if (rises) {
        if (!PlayerBody_isInAir(body)) {
            rises = false;
            PlayerEffects_playSoundAtBody(&body->effects, "COM2_Landing_L");
            PlayerEffects_makeStep(&body->effects, STEP_LAND);
        }
    }
    PlayerBody_moveInAir(body);
    --landFrames;
#ifdef VERSION_SCPS_15096
    if (landFrames == 0) {
#else
    if (landFrames == 0 && !PlayerBody_isInAir(body)) {
#endif
        PlayerEffects_playSoundAtBody(&body->effects, "COM2_Landing_M");
        PlayerEffects_makeStep(&body->effects, STEP_SHOCK);
    }
}

/*
 * "Die" by a fall out of the stage
 */

void PlayerDieFall::start()
{
    PlayerEffects_playSound(&body->effects, "COM2_Fall_B");
}

/* The numbers of the camera while he falls. */
void PlayerDieFallCamera::apply(void *camera)
{
    CameraNumbers *numbers = (CameraNumbers *)camera;
    numbers->limits.flags &= ~0x40;
    numbers->limits.heightSpeed = 0.1f;
    numbers->limits.distanceSpeed2 = 50.0f;
    numbers->limits.unknown_1C = 30.0f;
    numbers->limits.unknown_20 = 0.4f;
    numbers->limits.height = -200.0f;
    numbers->limits.distance = 100.0f;
    numbers->limits.heightSpeed2 = 10.0f;
    numbers->limits.distanceSpeed = 0.1f;
}

/*
 * "SpringDamage"
 */

/* He stands still for 10 frames. */
PlayerState *PlayerSpringDamage::begin()
{
    PlayerBody *body = this->body;
    body->stateFlags = STATE_NO_GADGET | STATE_KEEPS_GADGET | STATE_NO_HOLD | STATE_NO_FALL | STATE_NO_LEDGE;
    f32 zero = 0.0f;
    u128 still = makeVec(zero, zero, zero, zero);
    body->action = ACTION_PRICKED;
    setVelocity(body, still);
    waitFrames = updatesOf(10.4999981f);
    playOnce(body, playerMotion_makeWhole("dmg_s_prick"), 0, 1.0f);
    PlayerBody_startHitStop(body, 8);
    step = &PlayerSpringDamage::wait;
    return PlayerState_updateAll(this);
}

PlayerState *PlayerSpringDamage::wait()
{
    if (--waitFrames == 0) {
        step = &PlayerSpringDamage::jump;
        return PlayerState_updateAll(this);
    }
    return 0;
}

/* Up by 65 units in 1.5 seconds. */
PlayerState *PlayerSpringDamage::jump()
{
    PlayerBody *body = this->body;
    body->air = AIR_SPRING;
    setVelocity(body, 0);
    f32 from = body->mover.position.height.value;
    f32 rise = 65.0f;
    /* matching device: hides the number, so that the sum comes after the speed. */
    asm("" : "+f"(rise));
    f32 to = from + rise;
    f32 seconds = 1.5f;
    height.time = 0.0f;
    height.value = from;
    height.start = from;
    height.end = to;
    height.duration = seconds;
    height.curve = easeBump;
    height.time = lesser(height.time, seconds);
    playOnce(body, playerMotion_makeWhole("dmg_s_prick"), 0, 1.0f);
    step = &PlayerSpringDamage::fly;
    return PlayerState_updateAll(this);
}

/* The speed upwards is what takes him to `height` in this frame; when that is over he falls. The left stick moves him. */
PlayerState *PlayerSpringDamage::fly()
{
    PlayerBody *body = this->body;
    if (!body->air)
        return playerState_createLanded(body);
    if (PlayerBody_getLeftLength(body) < 0.5f)
        PlayerBody_slowDown(body, 0.85f);
    else
        PlayerBody_accelerate(body, 1.8f, 60.0f);
    Tween_update(&height);
    if (Tween_getPart(&height, height.time) < 1.0f)
        body->setRiseSpeed((height.value - body->mover.position.height.value) * body->frameRate);
    PlayerBody_turnToLeft(body, 5.2359867f);
    return 0;
}

void PlayerSpringDamageCamera::apply(void *camera)
{
    CameraNumbers *numbers = (CameraNumbers *)camera;
    f32 zero = 0.0f;
    numbers->limits.heightSpeed = zero;
    numbers->limits.distanceSpeed = zero;
    numbers->limits.flags &= ~0x40;
    numbers->limits.unknown_20 = game_pictureTime * 20.0f;
    numbers->limits.unknown_1C = 60.0f;
    numbers->limits.height = -10.0f;
    numbers->limits.distance = 48.0f;
    numbers->limits.heightSpeed2 = 0.1f;
    numbers->limits.distanceSpeed2 = 0.2f;
}

/*
 * "Holding"
 */

/* With kind 0 he stays where he is, also in the air; otherwise he falls. Kind 2 has the effect "fx_ape_reaction_sayaka" on top. */
PlayerState *PlayerHolding::begin()
{
    s16 handle[2];
    PlayerBody *body = this->body;
    s32 how = kind;
    body->stateFlags = STATE_NO_CATCH | STATE_KEEPS_COSTUME | STATE_NO_GADGET | STATE_KEEPS_GADGET | STATE_KEEPS_LANDING | STATE_NO_LEDGE
        | STATE_NO_KEEP_OFF;
    if (how == 0) {
        body->stateFlags = STATE_NO_CATCH | STATE_KEEPS_COSTUME | STATE_NO_GADGET | STATE_KEEPS_GADGET | STATE_KEEPS_LANDING | STATE_NO_FALL
            | STATE_NO_LEDGE | STATE_NO_KEEP_OFF;
    } else {
        if (how != 1) {
            handle[0] = -1;
            handle[1] = -1;
            PlayerEffects_playAtJoint(&body->effects, handle, 3, "fx_ape_reaction_sayaka", 1.0f);
            ((s16 *)EffectHandle_playback(handle))[1] = 2;
        }
        if (PlayerBody_isInAir(body))
            PlayerBody_leaveGround(body, AIR_FALL);
    }
    body->lookParts = 0;
    body->action = ACTION_HELD;
    play(body, playerMotion_makeWhole("dmg_s_kiss"), 0, 1.0f);
    speed = 0.0f;
    PlayerFace_setMood(&body->face, MOOD_HURT);
    PlayerEffects_say(&body->effects, VOICE_LINE(35));
    step = &PlayerHolding::struggle;
    return PlayerState_updateAll(this);
}

/* matching device: the numbers that the executable has at this place, those of PlayerHolding::struggle (in the folder damage). */
extern const f32 playerHoldingSlowDown = 0.9f, playerHoldingMost = 2.0f, playerHoldingStep = 0.5f, playerHoldingSpeed = 1.0f;
#ifdef VERSION_SCPS_15096
/* The next two as well, those of the destructors of "PressedDamage": this version has no view for PlayerDieNoEnergy, whose numbers fill the place in
 * the others. */
extern const f32 playerPressedDamageSafeSeconds = 1.5f, playerPressedDamageSafeSeconds2 = 1.5f;
#endif

/*
 * "PressedDamage"
 */

/* Flat on the ground; what he still has of a turn or a tilt goes away. */
PlayerState *PlayerPressedDamage::begin()
{
    PlayerBody *body = this->body;
    PlayerEffects *effects = &body->effects;
    PlayerBody_setUntouchable(body, 0.0f);
    body->mover.turn.time = 0.0f;
    body->stateFlags = STATE_NO_GADGET | STATE_KEEPS_GADGET | STATE_NO_HOLD | STATE_NO_LEDGE;
    body->mover.lean.time = 0.0f;
    body->mover.turn.start = body->mover.turn.value;
    body->mover.turn.duration = 0.2f;
    /* matching device: the registers of the numbers, and each time is limited after the angle was read. */
    register f32 leaning asm("$f4") = body->mover.lean.value;
    body->mover.lean.duration = 0.15f;
    register f32 turnTime asm("$f3");
    asm("min.s %0,%1,%2" : "=f"(turnTime) : "f"(0.0f), "f"(0.2f), "m"(body->mover.turn.start));
    body->mover.turn.time = turnTime;
    body->mover.lean.start = leaning;
    f32 leanTime;
    asm("min.s %0,%1,%2" : "=f"(leanTime) : "f"(0.0f), "f"(0.15f), "f"(leaning));
    body->mover.pivot = 0;
    (s32 &)body->air = AIR_NONE;
    body->mover.turn.end = 0.0f;
    (s32 &)body->action = ACTION_HURT;
    body->mover.lean.time = leanTime;
    body->mover.tilt.value = 0.0f;
    body->mover.tilt.end = 0.0f;
    body->mover.tilt.start = 0.0f;
    body->mover.turn.curve = easeInOutEarly;
    body->mover.tilt.duration = 0.0f;
    body->mover.tilt.time = 0.0f;
    body->mover.lean.end = 0.0f;
    body->mover.lean.curve = easeOut;
    PlayerBody_startSlide(body, -234.0f);
    playOnce(body, playerMotion_make("dmg_s_crush", MotionPart(1.0f, 5.0f)), 0, 1.0f);
    PlayerFace_setMood(&body->face, MOOD_HURT);
    PlayerEffects_makeStep(effects, STEP_SHOCK);
    if (fromHigh) {
        cameras_shake(3.0f, 3.0f, 0.5f, 0.0f);
        PlayerEffects_playSound(effects, "COM2_HipAttack");
        PlayerEffects_say(effects, 28);
    } else {
        PlayerEffects_say(effects, 26);
        PlayerEffects_playSoundAtBody(effects, "COM2_Landing_M");
    }
    step = &PlayerPressedDamage::lie;
    return PlayerState_updateAll(this);
}

PlayerState *PlayerPressedDamage::lie()
{
    if (--lieFrames == 0) {
        step = &PlayerPressedDamage::getUp;
        return PlayerState_updateAll(this);
    }
    return 0;
}

PlayerState *PlayerPressedDamage::getUp()
{
    playOnce(body, playerMotion_makeWhole("dmg_s_crushup"), 0, 1.0f);
    step = &PlayerPressedDamage::recover;
    return PlayerState_updateAll(this);
}

PlayerState *PlayerPressedDamage::recover()
{
    return playerState_createFromInput(body, StateRequest(REQUEST_REST_AT_END | REQUEST_MOVE | REQUEST_AIM | REQUEST_JUMP | REQUEST_LIE,
        25.0f, 4));
}

#ifndef VERSION_SCPS_15096
/* If there is a deep fall under him, the camera gets other numbers, and keeps them until the stage starts again. */
void PlayerDieCamera::apply(void *camera)
{
    LiquidArea *place = owner->body->ground.liquid;
    if (active || (place && place->kind == LIQUID_DEEP_FALL)) {
        CameraNumbers *numbers = (CameraNumbers *)camera;
        numbers->limits.heightSpeed = 0.1f;
        numbers->limits.distanceSpeed = 0.1f;
        numbers->limits.heightSpeed2 = 5.0f;
        active = true;
        numbers->limits.distanceSpeed2 = 5.0f;
        numbers->limits.flags &= ~0x40;
        numbers->limits.unknown_20 = 0.4f;
        numbers->limits.height = -100.0f;
        numbers->limits.distance = 100.0f;
        numbers->limits.unknown_1C = 30.0f;
    }
}
#endif

ClearedPointTween::ClearedPointTween()
{
    u128 zero = 0;
    flat.time = 0.0f;
    flat.duration = 0.0f;
    flat.curve = 0;
    flat.value = zero;
    flat.start = zero;
    flat.end = zero;
    height.time = 0.0f;
    height.duration = 0.0f;
    height.curve = 0;
    height.value = 0.0f;
    height.start = 0.0f;
    height.end = 0.0f;
}
