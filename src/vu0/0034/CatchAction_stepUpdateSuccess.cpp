#include "common.h"
#include "m2c_ee_packed.h"
#include "random_range.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies zero and the unit W lane. */
register Vec unit asm("vf0");

namespace {

struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };

typedef f32 (*Curve)(f32);

static inline f32 larger(f32 a, f32 b)
{
    f32 r;
    /* matching device: fixed operand order for max.s. */
    asm("max.s %0,%1,%2" : "=&f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 clampTo(f32 value, f32 limit)
{
    f32 r;
    /* matching device: as above, but the result may reuse the input register. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(value), "f"(limit));
    return r;
}

/* A value that runs from "from" to "to" along a curve. */
struct Tween {
    f32 time, duration;
    Curve curve;
    f32 value, from, to;
};

/* Starts a tween. The time is set first, from a variable. */
#define SET_TWEEN(tween, fn, target, length) \
    { \
        f32 start = 0.0f; \
        (tween).time = start; \
        (tween).curve = fn; \
        (tween).to = target; \
        (tween).duration = length; \
        (tween).time = clampTo(start, length); \
    }

#define MOVE_TWEEN(tween, fn, target, length) \
    do { \
        (tween).from = (tween).value; \
        SET_TWEEN(tween, fn, target, length); \
    } while (0)

#define START_TWEEN(tween, fn, first, target, length) \
    do { \
        (tween).value = first; \
        (tween).from = first; \
        SET_TWEEN(tween, fn, target, length); \
    } while (0)

struct Item {
    u8 pad[0x70];
    s32 type;
};
struct Group {
    u8 pad[4];
    Item **items;
    u8 pad8[0x14];
    s32 index;
};
struct Body {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x288];
    u8 state[0xE8];
    u8 sound[0x3C];
    Group *group;
    u8 pad410[0x280];
    Vec facing;
    u8 pad6A0[0x218];
    s32 mode;
    u8 pad8BC[4];
    f32 delay;
};
struct Event {
    f32 time;
    s32 motion;
    const char *sound;
};
struct Motion {
    s128 position;
    s128 direction;
    u8 pad20[4];
    f32 angle, speed;
    u8 pad2C[4];
    f32 f30, f34;
    u8 pad38[4];
    s32 slow;
    u8 pad40[0x30];
    s32 stage;
    f32 t74, t78, t7C;
    f32 turns, total, left;
    u8 pad8C[8];
    Event *event;
    u8 pad98[0x30];
    Tween fade;
    u8 padE0[0x18];
    Tween zoom;
};
struct State { void *handler, *arg; };
struct Action {
    void (**vtable)(Action *, s32, f32);
    u8 pad4[0x1C];
    Body *body;
    u8 pad24[12];
    Motion motion;
    State state;
    u8 pad148[0x38];
    s32 kind;
};
struct View;
struct ViewMethods { u8 pad[12]; void (*turn)(View *, s32, s128, f32); };
struct View { ViewMethods *vt; };

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

/* matching device: the result reuses the variable of the squared length, which decides its register. */
static inline Vec normalize(Vec v)
{
    Vec sq = __builtin_mips5900_vmul(15, v, v, v);
    sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
    sq = __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
    sq = __builtin_mips5900_vmulf(15, v, inv, v);
    return sq;
}

/* matching device: the same result as normalize, returned as a new value. */
static inline Vec direction(Vec v)
{
    Vec sq = __builtin_mips5900_vmul(15, v, v, v);
    sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
    sq = __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline f32 reducePeriod(f32 value, f32 period)
{
    f32 q = value / period;
    /* matching device: truncate in the FPU. */
    asm("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(q));
    return value - q * period;
}

}

extern "C" {
extern f32 game_pictureRate, game_pictureTime;
extern const char D_00712E18[];
extern const Name D_00712DF0;
extern const State CatchAction_Step_BeginRelease;
Tween *PlayerEffects_getCameraZoom(void *);
void Octaword_fromText(Name *, const char *);
void *effects_playScaled(void *, s128 *, s128, s128);
void *EffectHandle_playback(u16 *);
void CatchTarget_sendOff(Item *, s128, u8, s128);
void PlayerFace_setMood(void *, s32);
s32 AimTarget_getEntity(void *);
s32 isPlayer(s32);
s32 stage_isZeroA();
s32 stage_isSpecter();
void PlayerEffects_sayWithEcho(void *, s32, s32, f32);
void sound_play(const Name *);
void PlayerEffects_say(void *, s32);
void PlayerEffects_playSound(void *, const char *);
View *playerCamera_findInterface();
void cameraPunch_start(f32, f32, f32);
void CatchAction_endGetyou(Action *, u8);
s32 PlayerState_updateAll(Action *);
void CatchAction_shiftCamera(Action *);
void CatchAction_drawBlur(Action *, u8);
f32 easeLinear(f32);
f32 easeIn(f32);
f32 easeOut(f32);
f32 easeBump(f32);

static inline s32 pickMotion(Action *self)
{
    if (stage_isZeroA())
        return 10;
    if (stage_isSpecter())
        return 14;
    return self->kind != 1 ? 10 : 13;
}

/* Runs one frame of the staged knock-back action: starts the camera shake and zoom, the hit effect, the impact and
   the pick-up motion, plays the timed events, and hands over to the next action when the time is used up. */
s32 CatchAction_stepUpdateSuccess(Action *self)
{
    Body *body = self->body;
    Motion *motion = &self->motion;
    Item *item = body->group->items[body->group->index];
    s128 origin = self->motion.position;
    s32 stage = self->motion.stage;
    f32 ratio = self->motion.left / self->motion.total;
    f32 turn = self->motion.turns / (self->motion.total * game_pictureRate);
    Handle handle;
    Name name;
    self->vtable[10](self, stage, ratio);
    if (self->motion.slow > 0) {
        self->motion.slow--;
        turn *= 0.35f;
    }
    f32 &angle = self->motion.angle;
    f32 next = angle + turn * self->motion.speed;
    if (next < 0.0f)
        next = reducePeriod(next - 3.1415927f, 6.2831855f) + 3.1415927f;
    else
        next = reducePeriod(next + 3.1415927f, 6.2831855f) - 3.1415927f;
    /* The threshold is read before the angle is stored, as in retail. */
    f32 zoomAt = motion->t78;
    angle = next;
    if (ratio < zoomAt) {
        f32 zoomTo = randomRange(0.9f, 0.95f);
        f32 zoomTime = randomRange(game_pictureTime * 4.0f, game_pictureTime * 7.0f);
        MOVE_TWEEN(motion->zoom, easeLinear, zoomTo, zoomTime);
        motion->t78 = -1.0f;
        Tween *shake = PlayerEffects_getCameraZoom(body->sound);
        f32 shakeTo = randomRange(-10.0f, -20.0f);
        f32 shakeTime = randomRange(game_pictureTime * 30.0f, game_pictureTime * 40.0f);
        START_TWEEN(*shake, easeBump, 0.0f, shakeTo, shakeTime);
        f32 fadeFrom = randomRange(50.0f, 80.0f);
        f32 fadeTime = randomRange(0.3f, 0.5f);
        START_TWEEN(motion->fade, easeLinear, fadeFrom, 128.0f, fadeTime);
    }
    if (stage == 0 && ratio < motion->t74) {
        Octaword_fromText(&name, D_00712E18);
        Vec offset = (Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f);
        Vec point = __builtin_mips5900_vadd(15, (Vec)origin, offset, offset);
        s128 size = m2c_ee_vec4_bits(4.0f, 4.0f, 4.0f, 0.0f);
        effects_playScaled(&handle, &name.lo, (s128)point, size);
        ((u8 *)EffectHandle_playback(&handle.id))[1] = 1;
        if (randomUpTo(10.0f) < 4.0f)
            motion->slow = (s32)randomUpTo(12.0f);
        stage = 1;
    }
    if (stage == 1 && ratio < motion->t7C) {
        motion->f30 = randomRange(60.0f, 70.0f);
        /* matching device: the Japanese version makes this zero, used for the direction below, before the draw. */
        f32 none = 0.0f;
        motion->f34 = randomUpTo(80.0f);
        Vec from = (Vec)setY(body->position, body->height);
        Vec delta = __builtin_mips5900_vsub(15, (Vec)origin, from, from);
        Vec dir = normalize((Vec)setY((s128)delta, none));
        Vec sum = __builtin_mips5900_vmulf(15, dir, randomRange(0.5f, 6.0f), dir);
#ifdef VERSION_SCPS_15096
        Vec axis = (Vec)motion->direction;
#else
        /* matching device: a fixed register keeps the axis and its scaled copy apart. */
        register Vec axis asm("s1") = (Vec)motion->direction;
#endif
        Vec part = __builtin_mips5900_vmulf(15, axis, randomRange(1.0f, 4.0f), axis);
        sum = __builtin_mips5900_vadd(15, sum, part, sum);
        Vec up = (Vec)setY(0, randomRange(0.5f, 6.0f));
        sum = __builtin_mips5900_vadd(15, sum, up, sum);
        Vec hit = normalize(sum);
        if (item->type != 19) {
#ifdef VERSION_SCPS_15096
            CatchTarget_sendOff(item, (s128)hit, 1, (s128)axis);
#else
            CatchTarget_sendOff(item, (s128)hit, 1, motion->direction);
#endif
        }
        f32 hitFrom = randomRange(16.0f, 60.0f);
        f32 hitTime = randomRange(1.5f, 2.0f);
#ifdef VERSION_SCPS_15096
        /* The two tweens start together. */
        f32 start = 0.0f;
        motion->fade.value = hitFrom;
        motion->fade.from = hitFrom;
        motion->fade.time = start;
        motion->fade.curve = easeOut;
        motion->fade.to = 128.0f;
        motion->zoom.from = motion->zoom.value;
        motion->zoom.time = start;
        motion->zoom.curve = easeIn;
        motion->zoom.to = 0.0f;
        /* matching device: keeps the store of the duration after the store of the zoom target. */
        asm("" : "=m"(motion->fade.duration) : "m"(motion->zoom.to));
        motion->fade.duration = hitTime;
        motion->zoom.duration = 0.5f;
        motion->zoom.time = clampTo(start, 0.5f);
        motion->fade.time = clampTo(start, hitTime);
#else
        START_TWEEN(motion->fade, easeOut, hitFrom, 128.0f, hitTime);
        /* matching device: a fixed register for the old zoom value. */
        register f32 old asm("$f2") = motion->zoom.value;
        motion->zoom.from = old;
        SET_TWEEN(motion->zoom, easeIn, 0.0f, 0.5f);
#endif
        body->mode = 3;
        body->delay = 0.2f;
        PlayerFace_setMood(body->state, 10);
        stage = 2;
    }
    if (stage == 2 && ratio < 0.03f) {
        if (!isPlayer(AimTarget_getEntity(item))) {
            s32 id = pickMotion(self);
            if (self->kind == 2) {
                PlayerEffects_sayWithEcho(body->sound, id, 4, 0.155f);
                name = D_00712DF0;
                sound_play(&name);
            } else {
                PlayerEffects_say(body->sound, id);
            }
            if (self->kind == 2) {
                Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
                Vec dir = __builtin_mips5900_vsub(15, zero, body->facing, zero);
                dir = direction((Vec)setY((s128)dir, 0.0f));
                View *view = playerCamera_findInterface();
                view->vt->turn(view, 1, (s128)dir, 0.0f);
                self->motion.f34 = randomRange(-10.0f, -5.0f);
                self->motion.zoom.time = 0.0f;
                self->motion.zoom.value = 0.9f;
                self->motion.zoom.from = 0.9f;
                self->motion.zoom.to = 0.8f;
                self->motion.zoom.duration = 5.0f;
                self->motion.zoom.time = clampTo(self->motion.zoom.time, 5.0f);
                self->motion.zoom.curve = easeLinear;
                cameraPunch_start(0.5f, 20.0f, -10.0f);
            }
        }
        stage = 3;
    }
    for (;;) {
        Event *event = self->motion.event;
        if (event->time < 0.0f || event->time < ratio)
            break;
        if (!isPlayer(AimTarget_getEntity(item))) {
            if (event->motion != -1)
                PlayerEffects_say(body->sound, event->motion);
        }
        if (event->sound)
            PlayerEffects_playSound(body->sound, event->sound);
        self->motion.event++;
    }
    motion->stage = stage;
    motion->left = larger(motion->left - game_pictureTime, 0.0f);
    if (motion->left <= 0.0f) {
        CatchAction_endGetyou(self, 1);
        __builtin_memcpy(&self->state, &CatchAction_Step_BeginRelease, sizeof(State));
        return PlayerState_updateAll(self);
    }
    CatchAction_shiftCamera(self);
    CatchAction_drawBlur(self, 1);
    return 0;
}
}
