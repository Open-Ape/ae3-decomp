/* Advances the panel's resource by one frame and places it by its name. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef short Halves __attribute__((vector_size(16)));

static inline s32 equalHalf(s128 a, s128 b)
{
    Words mask = __builtin_mips5900_pceqw((Words)a, (Words)b);
    Halves packed = __builtin_mips5900_ppach((Halves)(s128)0, (Halves)mask);
    s128 full = (s128)packed;
    u64 bits = full;
    s32 result;
    /* matching device: test the inverted 64-bit mask. */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(~bits));
    return result;
}

struct Name { s128 lo, hi; };

struct Clip { u8 pad[8]; f32 length; };
struct Resource { Clip *clip; };

/* Offsets follow the accesses here and in the text update that calls this function. */
struct State {
    u8 pad000[0x180];
    Name current;
    f32 x, y;
    u8 pad1A8[0x30];
    Resource *resource;
    f32 time;
    u8 pad1E0[0x10];
    Vec base, offset;
    Name name;
    u8 pad230[0x10];
    s32 shown, frame;

    bool is(const Name &n) const;
};

extern "C" {
extern const Name D_006DBB40, D_006DBB60, D_006DBB80;
void func_0038D9CC(void *, s32);
void func_0038DAF0(void *, f32);
void func_0038F10C(void *, f32);
void func_0038F560(void *, f32);
void func_0038F858(void *, f32, f32, f32);
void func_0038F3CC(void *, f32);
void func_0038EBB8(void *, f32, f32);
}

inline bool State::is(const Name &n) const
{
    return equalHalf(current.lo, n.lo) && equalHalf(current.hi, n.hi);
}

static inline f32 low(s128 v)
{
    f32 f;
    /* matching device: read the low word as a float. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline f32 getX(s128 v) { return low(v); }
static inline f32 getY(s128 v) { return low((s128)__builtin_mips5900_prot3w((Words)v)); }

extern "C" void func_004CAD1C(State *self)
{
    Name hidden, fixed, moving;
    if (!self->resource || self->frame == self->shown)
        return;
    self->shown = self->frame;
    f32 step = 1.0f;
    self->time += step;
    if (self->time >= self->resource->clip->length)
        self->time -= self->resource->clip->length;
    func_0038D9CC(self->resource, 4);
    func_0038DAF0(self->resource, step);
    func_0038F10C(self->resource, self->time);
    func_0038F560(self->resource, self->time);
    func_0038F858(self->resource, self->time, step, step);
    func_0038F3CC(self->resource, self->time);
    if (self->is(hidden = D_006DBB40))
        return;
    if (self->is(fixed = D_006DBB60)) {
        func_0038EBB8(self->resource, self->x, self->y);
    } else if (self->is(moving = D_006DBB80)) {
        s128 at = (s128)__builtin_mips5900_vadd(15, self->base, self->offset, self->base);
        func_0038EBB8(self->resource, getX(at), getY(at));
    }
}
