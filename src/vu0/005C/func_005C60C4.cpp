/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    Vec4(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: pack the scalar pairs before joining them into one quadword. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
    }
    f32 y() const { return low((u128)__builtin_mips5900_prot3w((Words)q)); }
private:
    static f32 low(u128 v)
    {
        f32 f;
        /* matching device: extract the low word before the FPU transfer. */
        asm("sll %0,%1,0" : "=r"(f) : "r"(v));
        return f;
    }
};

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    Vec o;
    o = __builtin_mips5900_vadd(15, (Vec)a.q, (Vec)b.q, o);
    return Vec4((u128)o);
}

static inline Vec4 operator*(const Vec4 &a, f32 s)
{
    Vec o;
    o = __builtin_mips5900_vmulf(15, (Vec)a.q, s, o);
    return Vec4((u128)o);
}

static inline s32 equal(u128 a, u128 b)
{
    Words eq = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s32 r;
    /* matching device: reduce the lane mask to one flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    return r;
}

struct Name {
    u128 lo, hi;
    Name() {}
};

struct Handle {
    u16 index, generation;
};

struct Self {
    u8 pad0[0x30];
    Vec4 place;
    u8 pad40[0x90 - 0x40];
    Vec4 velocity;
    u8 padA0[0x2C0 - 0xA0];
    Name effect;
    u8 pad2E0[0x320 - 0x2E0];
    f32 floor;
    u8 pad324[0x360 - 0x324];
    Vec4 position;
    u8 pad370[0x3D0 - 0x370];
    Vec4 step;
    u8 pad3E0[0x3F0 - 0x3E0];
    s32 frames;
    f32 time;
};

extern "C" {
extern f32 D_00635488;
void func_0037A738(f32 *, f32) throw();
u128 func_00371F50() throw();
Name func_0035AB88(const char *) throw();
void func_00165578(Handle *, const Name &, u128) throw();
void func_005C66DC(Self *) throw();
void func_005C65E4(Self *) throw();
void func_005C64EC(Self *) throw();
void func_0020AF68(Self *) throw();
void func_005C60C4(Self *self);
}

static inline s32 named(Self *self, Name &empty)
{
    empty.lo = 0;
    u128 lo = self->effect.lo;
    /* matching device: keep the second store after the first name load. */
    *(volatile u128 *)&empty.hi = 0;
    s32 first = equal(lo, 0);
    s32 r = 0;
    if (first)
        r = equal(self->effect.hi, 0) != 0;
    /* matching device: keep the inversion as a separate XOR. */
    return r ^ 1;
}

static inline bool below(f32 a, f32 b) { return a < b; }

void func_005C60C4(Self *self)
{
    self->frames++;
    func_0037A738(&self->time, 1.0f);
    Vec step = (Vec)self->velocity.q;
    Vec push = (Vec)func_00371F50();
    push = __builtin_mips5900_vmulf(15, push, self->time, push);
    step = __builtin_mips5900_vadd(15, step, push, step);
    self->step = Vec4((u128)step);
    self->position = self->position + Vec4((u128)step) * D_00635488;
    if (self->frames == 2) {
        const Name *key = &self->effect;
        Name empty;
        if (named(self, empty)) {
            Name name = func_0035AB88((const char *)key);
            Handle handle;
            func_00165578(&handle, name, self->position.q);
        }
    }
    if (self->frames > 10)
        func_005C66DC(self);
    if (self->frames > 5)
        func_005C65E4(self);
    if (self->frames > 10 && self->time > 20.0f) {
        func_005C64EC(self);
        func_0020AF68(self);
    }
    if (self->frames > 10 && below(self->place.y(), self->floor)) {
        func_005C64EC(self);
        func_0020AF68(self);
    }
}
