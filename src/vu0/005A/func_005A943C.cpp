#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. Vectors travel as 128-bit integers and only
   become float vectors inside an operation. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Layouts inferred from the interpolation resets and the accesses below. */
struct VectorTrack { f32 time, duration; s32 curve, pad; u128 value, start, end; };
struct ScalarTrack { f32 time, duration; s32 curve; f32 value, start, end; };
struct Track { VectorTrack path; ScalarTrack height; };

struct Actor {
    u8 pad0[0xE0];
    u128 facing;
    u8 padF0[0x200 - 0xF0];
    Track velocity;
    u8 pad260[0x320 - 0x260];
    u128 normal;
    u8 pad330[4];
    s32 contact;
};

struct Slide;
typedef s32 (Slide::*Handler)();

struct Slide {
    u8 pad0[0x20];
    Actor *actor;
    u8 pad24[8];
    Handler next;
};

extern "C" {
s32 func_00351218(Slide *);
void func_00355A50(u128 *, u128, f32);
extern const Handler D_00710870;
}

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline f32 GetX(u128 v)
{
    f32 x;
    /* matching device: read the low word of the vector. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 GetY(u128 v) { return GetX(m2c_ee_prot3w(v)); }
static inline f32 GetZ(u128 v) { return GetX(m2c_ee_pcpyud(v, 0)); }

static inline u128 WithY(u128 v, f32 y)
{
    Pair xy;
    /* matching device: interleave the new Y with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(zw, xy);
}

static inline u128 Scale(u128 v, f32 f) { return (u128)__builtin_mips5900_vmulf(15, (Vec)v, f, (Vec)v); }

static inline u128 Cross(u128 a, u128 b)
{
    return (u128)__builtin_mips5900_vopmsub(__builtin_mips5900_vopmula((Vec)a, (Vec)b), (Vec)b, (Vec)a);
}

static inline u128 Up()
{
    Vec up;
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    return (u128)__builtin_mips5900_vaddbc(2, unit, unit, 8, up);
}

static inline f32 Length(u128 v)
{
    Vec d = (Vec)v;
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(GetX((u128)d));
}

static inline u128 Normalize(u128 v)
{
    /* The squared length and the result share one variable. */
    Vec r, t = (Vec)v;
    r = __builtin_mips5900_vmul(15, t, t, t);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    r = __builtin_mips5900_vmulf(15, t, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, r, 1)), r);
    return (u128)r;
}

/* Slide down the slope at 120 units along its normal, with a horizontal speed of at least 60. Hand over to the next
   state once the ground contact ends. */
extern "C" s32 func_005A943C(Slide *self)
{
    Actor *actor = self->actor;
    if (!(actor->contact & 2)) {
        self->next = D_00710870;
        /* matching device: the local reference keeps the last call from becoming a tail jump. */
        const s32 &value = func_00351218(self);
        return value;
    }

    u128 normal = actor->normal;
    u128 side = Cross(normal, Up());
    func_00355A50(&actor->facing, (u128)m2c_ee_vec4_bits(GetZ(side), 0.0f, GetX(side), 0.0f), 12.566369f);

    u128 motion = WithY(Scale(normal, 120.0f), 0.0f);
    if (Length(motion) < 60.0f)
        motion = Scale(Normalize(motion), 60.0f);
    f32 fall = -GetY(normal) * 60.0f;

    u128 flat = WithY(motion, 0.0f);
    actor->velocity.path.value = flat;
    actor->velocity.path.end = flat;
    actor->velocity.path.start = flat;
    actor->velocity.path.time = actor->velocity.path.duration = 0.0f;
    actor->velocity.height.value = fall;
    actor->velocity.height.end = fall;
    actor->velocity.height.start = fall;
    actor->velocity.height.time = actor->velocity.height.duration = 0.0f;
    return 0;
}
