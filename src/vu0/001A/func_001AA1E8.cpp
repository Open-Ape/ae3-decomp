/* matching device: -mvu0-use-vf1-vf31 enables VU0 register allocation. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

struct Vector { Vec v; };
struct Name { u128 lo, hi; };

/* Layouts inferred from the side step; they agree with the caller, func_001AA38C. */
struct Settings { u8 pad[0x1F8]; f32 accel, friction, limit; };
struct Model { u8 pad[0x40]; Vector position; };
struct Actor {
    u8 pad[0x34];
    Settings *settings;
    Model *model;
    u8 pad3C[0x7CC - 0x3C];
    f32 railSpeed;
    u8 pad7D0[0x20];
    Vector railPoint, railAxis;
};

extern "C" {
extern f32 D_00635488;
extern const Name D_00734760;
const Name *func_00275D5C(Model *, s32);
void func_00276234(Model *, const Vector *);
}

/* matching device: compare with the packed builtin and keep the three mask steps together. */
static inline s32 equal(u128 a, u128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s32 result;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(mask));
    return result;
}

static inline bool operator==(const Name &a, const Name &b)
{
    return equal(a.lo, b.lo) && equal(a.hi, b.hi);
}
static inline bool operator!=(const Name &a, const Name &b) { return !(a == b); }

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 k)
{
    Vec result = __builtin_mips5900_vmulf(15, v, k, v);
    return result;
}

static inline f32 lowWord(Vec v)
{
    f32 result;
    /* matching device: extract the low word before the transfer to the FPU. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(v));
    return result;
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return lowWord(d);
}

static inline f32 absolute(f32 value)
{
    f32 result;
    /* matching device: the helper keeps abs.s next to its compare and out of the branch delay slot. */
    asm("abs.s %0,%1" : "=f"(result) : "f"(value));
    return result;
}

static inline void accelerate(f32 &speed, f32 x, f32 amount)
{
    f32 value = speed;
    speed = x < 0.0f ? value - amount : value + amount;
}

static inline void slowDown(f32 &speed, f32 amount)
{
    if (absolute(speed) < amount)
        speed = 0.0f;
    else
        speed = speed >= 0.0f ? speed - amount : speed + amount;
}

/* Steers the side speed back to the rail and moves the model along the rail axis. */
extern "C" void func_001AA1E8(Actor *self)
{
    f32 x = dot(self->railAxis.v, sub(self->railPoint.v, self->model->position.v));
    if (absolute(x) > 5.0f && *func_00275D5C(self->model, 0) != D_00734760) {
        accelerate(self->railSpeed, x, self->settings->accel);
    } else {
        slowDown(self->railSpeed, self->settings->friction);
    }
    f32 limit = self->settings->limit;
    if (self->railSpeed != 0.0f && absolute(self->railSpeed) > limit)
        self->railSpeed = self->railSpeed < 0.0f ? -limit : limit;

    Vector position;
    position.v = add(self->model->position.v, scale(scale(self->railAxis.v, self->railSpeed), D_00635488));
    func_00276234(self->model, &position);
}
