// Moves the remote control car: keeps its trail effect alive while it drives, steers or coasts, moves it by its
// velocity with two collision passes, and tilts it to the ground.
#include "game/entity/RCCarEntity.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

typedef simd::Octaword Name;
struct Handle { u16 id, generation; };
struct Effect { s32 duration, frame; u128 *position, *direction; };
struct Owner { u8 pad[0x74]; u8 driving; };

extern "C" {
extern f32 D_00635488;
extern const char D_0070F280[];
s32 func_001651E4(Handle *);
void func_00165220(Handle *);
Name Octaword_fromText(const char *);
void *func_00165578(Handle *, const Name *, u128);
Effect *func_0016533C(Handle *);
void func_003556BC(RCCarVectorTrack *);
void func_003386A4(RCCarEntity *);
void func_003389B8(RCCarEntity *);
void func_00338FB8(RCCarEntity *, Vec *);
void func_00338D04(RCCarEntity *, Vec *);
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
    Name key = Octaword_fromText(text);
    func_00165578(&handle, &key, name);
    out = handle;
}

extern "C" void RCCarEntity_update(RCCarEntity *self)
{
    self->ramming = 0;
    f32 dt = D_00635488;
    self->time += dt;
    if (!self->airborne) {
        if (!self->stopped) {
            Handle *trail = (Handle *)self->trail;
            if (!func_001651E4(trail)) {
                setEffect(*(Handle *)self->trail, D_0070F280, *(u128 *)&self->position);
                Effect *effect = func_0016533C(trail);
                effect->duration = -1;
                effect->frame = 0;
                func_0016533C(trail)->position = (u128 *)&self->trailPosition;
                func_0016533C(trail)->direction = (u128 *)&self->trailDirection;
            }
        } else {
            Handle *trail = (Handle *)self->trail;
            if (func_001651E4(trail))
                func_00165220(trail);
        }
    } else {
        Handle *trail = (Handle *)self->trail;
        if (func_001651E4(trail))
            func_00165220(trail);
    }
    func_003556BC(&self->path);
    if (((Owner *)self->owner)->driving && self->time >= 0.2f)
        func_003386A4(self);
    else
        func_003389B8(self);
    Vec step;
    Vec *sp = &step;
    step = __builtin_mips5900_vmulf(15, (Vec)setY(*(u128 *)&self->velocity.value, self->velocityY.value), dt, self->velocity.value);
    func_00338FB8(self, sp);
    func_00338D04(self, sp);
    func_00338FB8(self, sp);
    u128 move = (u128)step;
    self->path.value = __builtin_mips5900_vadd(15, self->path.value, (Vec)setY(move, 0.0f), self->path.value);
    self->path.start = self->path.end = self->path.value = func_0047DACC(self->path.value, 0.0f);
    self->path.time = self->path.duration = 0.0f;
    f32 y = self->height.value + getY(move);
    self->height.start = self->height.end = self->height.value = y;
    self->height.time = self->height.duration = 0.0f;
    f32 tilt = wrap(dot(self->forward, self->normal) + getY((u128)step) * -0.174532905f);
    self->tiltStart = self->tilt;
    self->tiltEnd = tilt;
    self->tiltCurve = func_0057F64C;
    self->tiltDuration = 0.0500000007f;
    *(u128 *)&self->up = vec4(0.0f, 0.0f, 1.0f, 0.0f);
    self->tiltTime = 0.0f;
    f32 least = smaller(0.0f, 0.0500000007f);
    self->tiltTime = least;
    self->stopped = 0;
}
