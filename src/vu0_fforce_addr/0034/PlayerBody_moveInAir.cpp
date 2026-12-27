/* matching device: enable VU0 arithmetic and use -fforce-addr to form the angle address before the branch. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

static inline Vec combine(Vec v, Words lo)
{
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline Vec setY(Vec v, f32 y)
{
    Words lo;
    /* matching device: replace Y without converting the other lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return combine(v, lo);
}

static inline Vec loadForVelocity(const Vec &source, Vec &base, const f32 &speed)
{
    /* matching device: read speed into the register reused by the drag coefficient. */
    register f32 y asm("t7");
    asm volatile("lw %0,%1" : "=r"(y) : "m"(speed));
    /* matching device: prepare the zero argument during the vector load. */
    register f32 zero asm("$f12") = 0.0f;
    /* matching device: keep the original velocity in t3 for the later addition. */
    register Vec v asm("t3");
    asm volatile("lq %0,%1" : "=r"(v) : "m"(source));
    Words lo;
    /* matching device: replace Y without converting the other lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v), "f"(zero) : "t4");
    /* matching device: separate the Y insert from the high half copy. */
    asm("" : "+r"(lo) : "r"(v));
    base = v;
    return combine(v, lo);
}

static inline Vec loadForPosition(const Vec &source, const f32 &speed)
{
    /* matching device: read speed into the register reused by the drag coefficient. */
    register f32 y asm("t6");
    asm volatile("lw %0,%1" : "=r"(y) : "m"(speed));
    /* matching device: prepare the zero argument during the vector load. */
    register f32 zero asm("$f12") = 0.0f;
    /* matching device: load the horizontal components after the vertical speed. */
    Vec v;
    asm volatile("lq %0,%1" : "=r"(v) : "m"(source));
    /* matching device: leave t4 free for the upper pair of weights. */
    register Words lo asm("t3");
    /* matching device: replace Y without converting the other lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v), "f"(zero));
    /* matching device: separate the Y insert from the high half copy. */
    asm("" : "+r"(lo));
    return combine(v, lo);
}

static inline Vec velocityDrag(Vec v, f32 xz, f32 y, f32 dt)
{
    /* matching device: reuse the speed register for the horizontal weight. */
    register f32 k asm("t7") = xz;
    Words hi;
    /* matching device: pack the Z and W weights without conversion. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(0.0f), "r"(k));
    /* matching device: reuse t7 for the lower pair. */
    register Words lo asm("t7");
    /* matching device: pack the X and Y weights without conversion. */
    asm("ppacw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(k));
    Vec weights = (Vec)__builtin_mips5900_ppacw(hi, lo);
    Vec d = __builtin_mips5900_vmul(15, v, weights, v);
    return __builtin_mips5900_vmulf(15, d, dt, d);
}

static inline Vec positionDrag(Vec v, f32 xz, f32 y, f32 dt)
{
    /* matching device: reuse the speed register for the horizontal weight. */
    register f32 k asm("t6") = xz;
    /* matching device: reserve t4 for the upper pair. */
    register Words hi asm("t4");
    /* matching device: pack the Z and W weights without conversion. */
    asm("ppacw %0,%1,%2" : "=r"(hi) : "r"(0.0f), "r"(k));
    Words lo;
    /* matching device: pack the X and Y weights without conversion. */
    asm("ppacw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(k));
    Vec weights = (Vec)__builtin_mips5900_ppacw(hi, lo);
    Vec d = __builtin_mips5900_vmul(15, v, weights, v);
    return __builtin_mips5900_vmulf(15, d, dt, d);
}

extern "C" Vec Vector_withHeight(Vec, f32);
extern "C" f32 simd_getY(Vec);

/* Layout inferred from the repeated position and velocity updates. */
struct Track {
    f32 time, duration;
    u8 pad08[8];
    Vec value, target, start;
    f32 yTime, yDuration;
    u8 pad48[4];
    f32 y, targetY, startY;
};

struct Mover {
    u8 pad00[0x10];
    Track position;
    u8 pad70[0x200 - 0x70];
    Track velocity;
    u8 pad260[0x460 - 0x260];
    f32 dt;
    u8 pad464[0x84C - 0x464];
    s32 mode;
    u8 pad850[0x890 - 0x850];
    f32 angle, elapsed;
};

struct Params {
    u8 pad00[0x2C];
    f32 speed, field30, limit, step, gravity;
    u8 pad40[8];
    f32 limit3, step3;
    u8 pad50[8];
    f32 gravity3, gravityOther;
};

extern "C" {
void PlayerBody_accelerate(Mover *, f32, f32);
void PlayerBody_lean(Mover *, f32, f32, f32, f32);
s32 PlayerBody_hasInput(Mover *, s32);
extern s32 game_tvSystem;
extern Params *playerSettings;
}

static inline f32 absolute(f32 value)
{
    f32 r;
    /* matching device: schedule the absolute value after the threshold load. */
    asm("abs.s %0,%1" : "=f"(r) : "f"(value));
    return r;
}

extern "C" void PlayerBody_moveInAir(Mover *self)
{
    s32 mode = self->mode;
    if (!mode)
        return;
    f32 gravity = 0.0f;
    f32 degrees = 13.0f;
    PlayerBody_lean(self, 0.22689277f, 0.25f, degrees, 0.25f);
    f32 dt = self->dt;
    f32 frames = dt * 59.94f;
#ifndef VERSION_SCPS_15096
    bool slow = game_tvSystem == 1;
#endif
    if (mode == 1)
        return;
    if (mode == 2) {
        f32 speed = playerSettings->speed;
        if (self->velocity.y >= speed - 44.955f && self->velocity.y < speed - 11.988f && !PlayerBody_hasInput(self, 9)) {
#ifdef VERSION_SCPS_15096
            f32 scale = frames;
#else
            f32 scale = slow ? frames * 0.35f : frames;
#endif
            Vec base;
            Vec delta = velocityDrag(loadForVelocity(self->velocity.value, base, self->velocity.y), -0.1f, -0.2f, scale);
            self->velocity.value = __builtin_mips5900_vadd(15, base, setY(delta, 0.0f), base);
            self->velocity.target = self->velocity.start = self->velocity.value =
                Vector_withHeight(self->velocity.value, 0.0f);
            self->velocity.time = self->velocity.duration = 0.0f;
            f32 y = self->velocity.y + simd_getY(delta);
            self->velocity.targetY = self->velocity.startY = self->velocity.y = y;
            self->velocity.yTime = self->velocity.yDuration = 0.0f;
        }
#ifdef VERSION_SCPS_15096
        gravity = playerSettings->gravity;
        if (absolute(self->velocity.y) < 23.976f)
            gravity -= gravity * frames * 0.77f;
        PlayerBody_accelerate(self, playerSettings->step, playerSettings->limit);
#else
        gravity = playerSettings->gravity * frames;
        f32 factor = slow ? frames * 0.71875f : frames;
        if (absolute(self->velocity.y) < 23.976f)
            gravity *= 0.23f / factor;
        PlayerBody_accelerate(self, playerSettings->step * frames, playerSettings->limit);
#endif
        self->angle = 3.1415923f;
        self->elapsed = 0.0f;
    } else if (mode == 3) {
        self->elapsed += dt;
        if (self->elapsed < dt * 8.0f) {
            Vec delta = positionDrag(loadForPosition(self->velocity.value, self->velocity.y), -0.7f, -0.9f, dt);
            self->position.value =
                __builtin_mips5900_vadd(15, self->position.value, setY(delta, 0.0f), self->position.value);
            self->position.target = self->position.start = self->position.value =
                Vector_withHeight(self->position.value, 0.0f);
            self->position.time = self->position.duration = 0.0f;
            f32 y = self->position.y + simd_getY(delta);
            self->position.targetY = self->position.startY = self->position.y = y;
            self->position.yTime = self->position.yDuration = 0.0f;
        } else {
#ifdef VERSION_SCPS_15096
            gravity = playerSettings->gravity3;
            if (absolute(self->velocity.y) < 23.976f)
                gravity -= gravity * frames * 0.76f;
            PlayerBody_accelerate(self, playerSettings->step3, playerSettings->limit3);
#else
            gravity = playerSettings->gravity3 * frames;
            if (absolute(self->velocity.y) < 23.976f)
                gravity *= 0.24f / frames;
            PlayerBody_accelerate(self, playerSettings->step3 * frames, playerSettings->limit3);
#endif
        }
        self->angle = self->elapsed < dt * 12.0f ? 10.471973f : 3.1415923f;
    } else {
        gravity = playerSettings->gravityOther;
    }
    f32 limit = 359.63998f;
    f32 speed = ((self->velocity.y - gravity) >? -limit) <? limit;
    self->velocity.yTime = 0.0f;
    /* matching device: complete the clamp between the two timer stores. */
    asm("" : : "f"(speed));
    self->velocity.targetY = self->velocity.startY = self->velocity.y = speed;
    self->velocity.yDuration = 0.0f;
}
