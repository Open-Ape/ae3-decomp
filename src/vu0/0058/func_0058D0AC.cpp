#include "common.h"
#include "m2c_ee_packed.h"

namespace {
typedef float Vec __attribute__((vector_size(16)));

/* Offsets inferred from the two actors, their motion tracks and the shared parry states. */
struct VectorTrack { f32 time, duration; s32 curve, pad; u128 value, start, end; };
struct ScalarTrack { f32 time, duration; s32 curve; f32 value, start, end; };
struct Track { VectorTrack path; ScalarTrack height; };
struct Shake { u8 pad[0x10]; Vec offset; };
struct Body { u8 pad[0xC]; Shake *shake; };
struct Actor {
    u8 pad[0x200];
    Track velocity;
    u8 pad260[0x2E4 - 0x260];
    Body *body;
    u8 pad2E8[0x460 - 0x2E8];
    f32 scale;
    u8 pad464[0x680 - 0x464];
    Vec target;
};
struct Owner { u8 pad[4]; Actor *actor; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 pad24[8];
    Owner *owner;
    u8 pad30[0x10];
    Vec direction;
    s32 count, delay, kind;
};
struct Name { u128 data[2]; };
struct Handle { u16 id, generation; };
struct Random;

/* matching device: vf0 minus itself supplies the zero vector. */
register Vec unit asm("vf0");
}

extern "C" {
extern Random D_00698E48;
extern f32 D_00635484;
extern const char D_0070BB98[], D_0070BBB0[];
f32 func_0036F548(Random *, f32, f32);
Vec *func_00344E88(Actor *);
u128 func_0044BD3C(f32, f32, f32, f32);
u128 func_00468E24(Vec *, u128);
u128 func_0047DACC(u128, f32);
u128 func_0044C3C8(u128, f32);
Name func_0035AB88(const char *);
void *func_00165494(Handle *, const Name &, u128, u128, u128);
s32 func_003439A0(Actor *, s32);
void func_0020C0F8(f32, f32, f32, f32);
void func_00168838(f32, f32);
void func_00168AD8(f32, f32);
void func_00168968(f32, f32, f32);
}

static inline Vec scaled(u128 v, f32 s)
{
    Vec a = (Vec)v;
    Vec r;
    r = __builtin_mips5900_vmulf(15, a, s, r);
    return r;
}

static inline u128 negate(Vec v)
{
    /* matching device: the result is written over the zero vector, which sets its register. */
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, zero);
    zero = __builtin_mips5900_vsub(15, zero, v, v);
    return (u128)zero;
}

/* matching device: X and Y are packed before Z and W, the reverse of the shared vector helper. */
static inline u128 pack(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = m2c_ee_ppacw_bits(y, x);
    u128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

#ifdef VERSION_SCPS_15096
/* The Japanese version draws its random numbers inline; this one is between 0 and 1. */
static inline f32 randomUnit()
{
    Vec v;
    /* matching device: draw the next number (1 to 2) from the VU0 random register, in statement order. */
    asm volatile("vrnext.x %0,R" : "=j"(v));
    v = __builtin_mips5900_vsubbc(1, v, unit, 8, v);
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 between(f32 low, f32 high) { return randomUnit() * (high - low) + low; }
#else
static inline f32 between(f32 low, f32 high) { return func_0036F548(&D_00698E48, low, high); }
#endif

/* The point halfway between the hand, moved ahead by one step, and the target. */
static inline u128 guardPoint(Actor *actor)
{
    Vec *matrix = func_00344E88(actor);
    Vec point = (Vec)func_00468E24(matrix, func_0044BD3C(2.5f, 13.0f, 8.0f, 1.0f));
    f32 height = actor->velocity.height.value;
    Vec step = (Vec)func_0047DACC(actor->velocity.path.value, height);
    step = __builtin_mips5900_vmulf(15, step, actor->scale, step);
    point = __builtin_mips5900_vadd(15, point, step, point);
    Vec target = __builtin_mips5900_vmulf(15, actor->target, 0.5f, actor->target);
    point = __builtin_mips5900_vmulf(15, point, 0.5f, point);
    point = __builtin_mips5900_vadd(15, point, target, point);
    return func_0044C3C8((u128)point, 1.0f);
}

/* The sparks and the shaking of a held guard. */
extern "C" void func_0058D0AC(Action *self)
{
    Actor *actor = self->actor;
    if (self->kind == 1) {
        u128 direction = (u128)self->direction;
#ifdef VERSION_SCPS_15096
        f32 k = randomUnit() * 2.0f;
#else
        f32 k = between(0.0f, 2.0f);
#endif
        actor->body->shake->offset = scaled(direction, k);
    }
    if (--self->delay <= 0) {
        u128 point = guardPoint(self->owner->actor);
        u128 back = negate(self->direction);
        {
            Handle handle;
            Name name = func_0035AB88(D_0070BB98);
            func_00165494(&handle, name, point, pack(2.0f, 2.0f, 2.0f, 0.0f), back);
        }
        if (self->kind == 1) {
            f32 push = func_003439A0(actor, 2) ? -10.0f : 0.0f;
            f32 size = between(2.3f, 3.0f);
            {
                Handle handle;
                Name name = func_0035AB88(D_0070BBB0);
                Vec offset = __builtin_mips5900_vmulf(15, (Vec)back, push, offset);
                offset = __builtin_mips5900_vsub(15, (Vec)point, offset, offset);
                func_00165494(&handle, name, (u128)offset, pack(size, size, size, 0.0f), back);
            }
            func_0020C0F8(between(0.2f, 0.5f), 3.0f, 0.8f, 0.0f);
            func_00168838(0.8f, 0.6f);
            func_00168AD8(0.8f, 0.3f);
            func_00168968(0.8f, 0.0f, -4.0f);
        }
        self->delay = (s32)(between(1.0f, 2.0f) * D_00635484);
    }
}
