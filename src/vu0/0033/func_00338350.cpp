// Moves the remote control car: keeps its trail effect alive while it drives, steers or coasts, moves it by its
// velocity with two collision passes, and tilts it to the ground.
#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

struct Name { s128 key[2]; };
struct Handle { u16 id, generation; };
struct Effect { s32 duration, frame; u128 *position, *direction; };
struct Track {
    f32 time, duration;
    u8 pad08[8];
    Vec value, target, start;
    f32 yTime, yDuration;
    u8 pad48[4];
    f32 y, targetY, startY;
};
struct Tween {
    f32 time, duration;
    f32 (*curve)(f32);
    f32 pad0C, value, from, to;
};
struct Owner { u8 pad[0x74]; u8 driving; };
/* The owner, velocity and effect fields are inferred from their uses. */
struct Car {
    u8 pad[0x30];
    u128 name;
    u8 pad40[0x18];
    Owner *owner;
    u8 pad5C[0x74];
    Track position;
    u8 pad130[0x70];
    Vec heading;
    u8 pad1B0[0x70];
    Tween tilt;
    u8 pad23C[0x94];
    u128 velocity;
    u8 pad2E0[0x2C];
    f32 rise;
    u8 pad310[0x10];
    u128 up;
    u8 pad330[0x80];
    Vec normal;
    u8 pad3C0[0x2C];
    f32 time;
    u8 pad3F0[8];
    u8 active, pad3F9[2], airborne, stopped;
    u8 pad3FD[7];
    Handle trail;
    u8 pad408[8];
    u128 trailPosition, trailDirection;
};

extern "C" {
extern f32 D_00635488;
extern const char D_0070F280[];
s32 func_001651E4(Handle *);
void func_00165220(Handle *);
Name func_0035AB88(const char *);
void *func_00165578(Handle *, const Name *, u128);
Effect *func_0016533C(Handle *);
void func_003556BC(Track *);
void func_003386A4(Car *);
void func_003389B8(Car *);
void func_00338FB8(Car *, Vec *);
void func_00338D04(Car *, Vec *);
Vec func_0047DACC(Vec, f32);
f32 func_0057F64C(f32);
}

static inline f32 truncate(f32 value)
{
    f32 result;
    /* matching device: round to a whole number without leaving the FPU. */
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(result) : "f"(value));
    return result;
}

static inline f32 reduce(f32 value, f32 period)
{
    return value - truncate(value / period) * period;
}

/* Wraps an angle to [-pi, pi]. */
static inline f32 wrap(f32 angle)
{
    if (angle < 0.0f)
        return reduce(angle - 3.1415927f, 6.2831855f) + 3.1415927f;
    return reduce(angle + 3.1415927f, 6.2831855f) - 3.1415927f;
}

static inline f32 smaller(f32 a, f32 b)
{
    f32 r;
    /* matching device: fixed operand order for min.s. */
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline u128 pack(f32 x, f32 y)
{
    u128 r;
    /* matching device: pack the two scalar words directly. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

static inline u128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = pack(x, y);
    u128 zw = pack(z, w);
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

static inline u128 setY(u128 v, f32 y)
{
    Words lo;
    /* matching device: replace the Y word without converting the float. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline f32 getX(u128 v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(u128 v) { return getX((u128)__builtin_mips5900_prot3w((Words)v)); }

static inline f32 dot(Vec a, Vec b)
{
    Vec p = __builtin_mips5900_vmul(15, a, b, a);
    p = __builtin_mips5900_vaddbc(11, p, p, 2, p);
    p = __builtin_mips5900_vaddbc(15, p, p, 4, p);
    return getX((u128)p);
}

/* Starts the named effect and keeps its handle. */
static inline void setEffect(Handle &out, const char *text, const u128 &name)
{
    Handle handle;
    Name key = func_0035AB88(text);
    func_00165578(&handle, &key, name);
    out = handle;
}

extern "C" void func_00338350(Car *self)
{
    self->active = 0;
    f32 dt = D_00635488;
    self->time += dt;
    if (!self->airborne) {
        if (!self->stopped) {
            Handle *trail = &self->trail;
            if (!func_001651E4(trail)) {
                setEffect(self->trail, D_0070F280, self->name);
                Effect *effect = func_0016533C(trail);
                effect->duration = -1;
                effect->frame = 0;
                func_0016533C(trail)->position = &self->trailPosition;
                func_0016533C(trail)->direction = &self->trailDirection;
            }
        } else {
            Handle *trail = &self->trail;
            if (func_001651E4(trail))
                func_00165220(trail);
        }
    } else {
        Handle *trail = &self->trail;
        if (func_001651E4(trail))
            func_00165220(trail);
    }
    func_003556BC(&self->position);
    if (self->owner->driving && self->time >= 0.2f)
        func_003386A4(self);
    else
        func_003389B8(self);
    Vec step;
    Vec *sp = &step;
    step = __builtin_mips5900_vmulf(15, (Vec)setY(self->velocity, self->rise), dt, (Vec)self->velocity);
    func_00338FB8(self, sp);
    func_00338D04(self, sp);
    func_00338FB8(self, sp);
    u128 move = (u128)step;
    self->position.value = __builtin_mips5900_vadd(15, self->position.value, (Vec)setY(move, 0.0f), self->position.value);
    self->position.target = self->position.start = self->position.value = func_0047DACC(self->position.value, 0.0f);
    self->position.time = self->position.duration = 0.0f;
    f32 y = self->position.y + getY(move);
    self->position.targetY = self->position.startY = self->position.y = y;
    self->position.yTime = self->position.yDuration = 0.0f;
    f32 tilt = wrap(dot(self->heading, self->normal) + getY((u128)step) * -0.174532905f);
    self->tilt.from = self->tilt.value;
    self->tilt.to = tilt;
    self->tilt.curve = func_0057F64C;
    self->tilt.duration = 0.0500000007f;
    self->up = vec4(0.0f, 0.0f, 1.0f, 0.0f);
    self->tilt.time = 0.0f;
    f32 least = smaller(0.0f, 0.0500000007f);
    self->tilt.time = least;
    self->stopped = 0;
}
