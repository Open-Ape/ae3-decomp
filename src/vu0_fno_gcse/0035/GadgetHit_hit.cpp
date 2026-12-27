/* Applies a contact between the action in self and target, then starts the reaction, sounds and effects. */
/* matching device: the folder's -mvu0-use-vf1-vf31 enables the vector registers; -fno-gcse keeps the repeated tests of
   the answer. */
#include "common.h"
#include "m2c_ee_packed.h"
#include "random_range.h"
#include "motion_time.h"
#include "game/entity/parts.h"

namespace {
/* Inferred from the contact query, hit message and animation updates. */
typedef float Vec __attribute__((vector_size(16)));
struct Message { s128 direction, point; f32 power; s128 key; s64 serial; };
struct Target;
struct VTable {
    void *pad[2];
    void **(*parts)(Target *, s128);
    void *gap[3];
    s32 (*hit)(Target *, Target *, s32, Message *);
};
struct Target { VTable *vt; u8 pad[0x2C]; Vec position;  u8 gap[8]; s32 kind; };
struct Actor {
    u8 pad[0xE0];
    Vec facing;
    u8 padF0[0x110];
    f32 dx, dy;
    Vec velocity, velocity1, velocity2;
    f32 ax, ay, pad248, height, height1, height2;
    u8 pad258[0x178];
    u8 sound[0xBC];
    s32 flags;
    u8 pad490[0x3C0];
    u8 special;
};
struct End { Vec pos; f32 radius; };
struct Action;
struct Callbacks { void *pad[7]; void (*finish)(Action *, s32); };
struct Action {
    Callbacks *vt;
    s32 pad04;
    s64 serial;
    Target *source;
    f32 power;
    s32 pad18, flags, pad20;
    End *start, *end;
    Actor *actor;
    u8 pad30[0x10];
    s128 point; Vec direction;
};
struct Hits { s32 pad, count; u8 gap[8]; };
struct Motion { u8 pad[0x30]; f32 time; };
struct Node { u8 pad[0x148]; Motion *motion; };
struct Model { u8 pad[8]; Node *node; };
struct Name { s128 key[2]; };
struct Handle { u16 id, generation; };

/* matching device: use VU0 and the unit W component of vf0. */
register Vec unit asm("vf0");

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scaled(Vec v, f32 scale) { return __builtin_mips5900_vmulf(15, v, scale, v); }

static inline Vec setY(Vec v, f32 y)
{
    s128 lo;
    /* matching device: merge Y without changing the other three lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), lo);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: read the low word through a general register. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(s128 v) { return getX((Vec)m2c_ee_prot3w(v)); }

static inline Vec dot(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

/* The X and Y pair is packed before the Z and W pair. */
static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}
}

extern "C" {
extern s128 D_00713260, D_00713270;
extern const char D_00713280[], D_00713298[], D_007132B0[], D_007132C8[];
extern const char D_007132D8[], D_007132E8[], D_007132F8[], D_00713310[];
s32 isPlayer(s32);
/* matching device: the point and the center are declared as s128; the definition takes and returns float vectors. */
s128 GadgetHit_limitDistance(Action *, Vec, s128, f32);
void *getPlayer();
void FoundObjects_constructInCapsule(Hits *, Vec, Vec, f32, void *, s32);
void EntityHitList_destruct(Hits *);
s32 Debris_launch(void *, Vec, s128, f32, f32);
s32 player_getCostume();
s32 PlayerBody_isInAir(Actor *);
/* matching device: the quadword is passed as a float vector. */
s128 Vector_withHeight(Vec, f32);
/* matching device: the result is used as a model pointer. */
Model *PlayerBody_getMotion(Actor *);
void PlayerBody_startHitStop(Actor *, s32);
void PlayerBody_slowDown(Actor *, f32);
void PlayerBody_stopPush(Actor *);
f32 easeOut(f32);
/* matching device: the direction is a float vector and the mode is a curve function. */
void PlayerBody_startPush(Actor *, Vec, f32 (*)(f32), f32, f32);
/* matching device: the result is used as a text pointer. */
const char *player_getHitEffect();
void PlayerEffects_playSoundAtBody(void *, const char *);
void PlayerEffects_playSoundAtBodyWithVolume(void *, const char *, f32);
void Octaword_fromText(Name *, const char *);
/* matching device: the last vector is declared as a float vector; the definition takes it as s128. */
void *effects_playAlong(Handle *, Name *, s128, s128, Vec);
void cameras_shake(f32, f32, f32, f32);
/* matching device: the last vector is declared as a float vector; the definition takes it as s128. */
void PlayerBody_reportHit(Actor *, s32, s128, Vec);

s32 GadgetHit_hit(Action *self, Target *target, s32 arg)
{
    Message message;
    Hits hits;
    Handle handle;
    Name name;

    Actor *actor = self->actor;
    if (!target || isPlayer((s32)target))
        return 0;

    Vec a = self->start->pos, b = self->end->pos;
    Vec center = scaled(add(a, b), 0.5f);
    s128 pos = *(s128 *)&target->position;
    s128 middle = (s128)center;
    f32 y = getY(middle) * 0.5f + getY(pos) * 0.5f;
    Vec u = scaled(center, 0.4f);
    Vec v = scaled((Vec)pos, 0.6f);
    Vec rough = add(u, v);
    s128 point = GadgetHit_limitDistance(self, setY(rough, y + 4.0f), middle, 8.0f);
    Target *source = self->source;
    Vec level = setY(sub((Vec)point, source->position), 0.0f);
    Vec length = dot(level);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, length, 1));
    Vec dir = scaled(level, q);
    self->point = point;
    /* The flag is read before the direction is stored. */
    u8 special = actor->special;
    self->direction = dir;
    s128 key = special ? D_00713260 : (s128)0;
    f32 power = self->power;
    message.direction = (s128)dir;
    message.point = point;
    message.power = power;
    message.key = key;
    message.serial = self->serial;

    /* matching device: keep the contact result in the stack slot read after the query. */
    s32 result = 0;
    if (power <= 0.0f) {
        f32 radius = self->start->radius;
        Vec first = self->start->pos;
        Vec second = self->end->pos;
        FoundObjects_constructInCapsule(&hits, first, second, radius, getPlayer(), 8);
        s32 outcome = 2;
        if (result < hits.count)
            outcome = 0;
        result = outcome;
        EntityHitList_destruct(&hits);
    } else {
        result = target->vt->hit(target, source, arg, &message);
    }

    s32 status = result;
    if ((status ^ 1) == 0 || (status ^ 2) == 0) {
        s32 strong = self->power >= 15.0f;
        FinishBlowPart *finish = (FinishBlowPart *)target->vt->parts(target, D_00713270);
        if (finish) {
            for (s32 i = 0; i < 2; i++) {
                void *part = finish->pieces[i];
                if (part) {
                    Vec push = strong ? scaled(dir, Random_float(&gameRandom, 2.0f, 3.0f)) : dir;
                    Debris_launch(part, push, point, 0.0f, self->power * 0.099999994f);
                }
            }
        }
        Vec relative = sub((Vec)pos, self->source->position);
        f32 squared = getX(dot(setY(relative, 0.0f)));
        f32 distance = __builtin_sqrtf(squared);
        f32 weight = (30.0f - distance) * 0.049999997f;
        f32 clipped = weight >? 0.0f;
        weight = clipped <? 1.0f;
        f32 speed = weight * 1.5f + 1.0f;
        f32 base = 0.1f;
        bool mode3 = player_getCostume() == 3;
        bool mode6 = player_getCostume() == 6;
        s32 active = PlayerBody_isInAir(actor);
        if ((result ^ 1) != 0)
            weight *= 0.5f;
        s32 variant = Random_int(&gameRandom, 0, 2);
        s32 reaction = 3;
        if (self->power != 0.0f) {
            if (mode3) {
                reaction = variant + 4;
                if (active) {
                    reaction = variant + 2;
                    Vec offset = setY(scaled(actor->facing, 0.5f), 0.0f);
                    Vec moved = add(actor->velocity, offset);
                    actor->velocity = moved;
                    Vec flat = (Vec)Vector_withHeight(moved, 0.0f);
                    actor->velocity1 = actor->velocity2 = actor->velocity = flat;
                    actor->dx = actor->dy = 0.0f;
                    f32 height = actor->height + 0.5f;
                    actor->height1 = actor->height2 = actor->height = height;
                    actor->ax = actor->ay = 0.0f;
                }
            } else {
                reaction = variant + (s32)(weight * 4.0f) + 6;
                if (strong && !mode6) {
                    reaction += Random_int(&gameRandom, 6, 9);
                    speed *= 3.0f;
                }
                if (PlayerBody_isInAir(actor))
                    reaction -= 3;
            }
        }
        f32 frames = motionFrames(PlayerBody_getMotion(actor)->node->motion->time) + 0.25f;
        PlayerBody_getMotion(actor)->node->motion->time = motionTime(frames);
        PlayerBody_startHitStop(actor, reaction);
        if (mode3)
            PlayerBody_slowDown(actor, 0.5f);
        else if (PlayerBody_isInAir(actor))
            PlayerBody_slowDown(actor, 0.3f);
        else if (target->kind == 5)
            PlayerBody_stopPush(actor);
        else
            PlayerBody_startPush(actor, dir, easeOut, -speed, speed * 0.07f);

        if ((result ^ 1) == 0) {
            const char *effect = player_getHitEffect();
            f32 size = 1.0f;
            if (player_getCostume() == 1) {
                PlayerEffects_playSoundAtBody(actor->sound, D_00713280);
                PlayerEffects_playSoundAtBody(actor->sound, D_00713298);
                effect = D_007132B0;
                size = randomRange(0.8f, 1.0f);
            } else if (mode3) {
                effect = D_007132C8;
                size = randomRange(2.0f, 3.0f);
                PlayerEffects_playSoundAtBody(actor->sound, D_007132D8);
                PlayerEffects_playSoundAtBodyWithVolume(actor->sound, D_007132E8, 0.75f);
            } else if (mode6) {
                effect = D_007132F8;
                PlayerEffects_playSoundAtBody(actor->sound, D_007132E8);
                PlayerEffects_playSoundAtBody(actor->sound, D_00713310);
                size = randomRange(1.0f, 1.5f);
            } else {
                PlayerEffects_playSoundAtBody(actor->sound, D_007132E8);
                size = randomRange(1.3f, 1.5f);
                if (player_getCostume() == 7) {
                    weight = 0.0f;
                    size = 1.0f;
                    speed = 0.1f;
                    base = 0.05f;
                }
            }
            Octaword_fromText(&name, effect);
            effects_playAlong(&handle, &name, point, pack(size, size, size, 0.0f), dir);
            cameras_shake(base + weight * 0.1f + speed * 0.02f, 2.0f, 0.3f, 0.0f);
        }
        if ((result ^ 1) == 0)
            actor->flags |= 0x2000;
        else if (!(self->flags & 2))
            PlayerBody_reportHit(actor, 8, point, dir);
        self->vt->finish(self, result);
        return 1;
    }
    if ((status ^ 3) == 0) {
        if (!(self->flags & 2))
            PlayerBody_reportHit(actor, 2, point, dir);
        self->vt->finish(self, result);
    }
    return 0;
}
}
