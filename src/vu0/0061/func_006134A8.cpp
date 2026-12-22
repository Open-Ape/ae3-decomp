/* matching device: -mvu0-use-vf1-vf31 for the vector math. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: vf0 is the constant (0, 0, 0, 1). */
register v4sf unit asm("vf0");

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    f32 x() const { return low(q); }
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

static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vsub(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

struct Target {
    u8 pad[0x30];
    Vec4 position;
};

/* The stick state: a unit direction in the world and how far the stick is pushed. */
class Pad {
    u8 pad[0x40];
    Vec4 dir;
    u8 pad50[0x10];
    f32 power;

public:
    const Vec4 &direction() const { return dir; }
    f32 strength() const { return power; }
};

/* Field roles inferred from the state, timer and position tests. */
struct Actor {
    u8 pad[0x30];
    Vec4 position;
    u8 pad40[0xA8];
    f32 height;
    u8 padEC[0x9C];
    s32 mode;
    u8 pad18C[0x18];
    u8 pending[0xC];
    Vec4 center;
    u8 near;
    u8 pad1C1[0x33];
    u8 onPath;
    Vec4 origin;
    u8 pad210[0x60];
    Vec4 end;
    u8 pad280[0xD0];
    s32 state;
    u8 pad354[0x1C];
    f32 idleTime;
    u8 pad374[0xC];
    u8 touched;
};

extern "C" {
extern const Pad D_00649730;
Target *func_00221644();
f32 func_0037A6E4(f32 *);
void func_0037A780(void *);
void func_0037A788(void *);
s32 func_0037A8AC(s32);
u128 func_0047DACC(u128, f32);
}

static inline f32 absolute(f32 f)
{
    /* matching device: use the scalar FPU absolute value. */
    asm("abs.s %0,%1" : "=f"(f) : "f"(f));
    return f;
}

static inline Vec4 normalized(Vec4 a)
{
    v4sf v = (v4sf)a.q;
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
    return Vec4((u128)d);
}

static inline f32 dot(const Vec4 &a, const Vec4 &b)
{
    v4sf t = (v4sf)b.q;
    t = __builtin_mips5900_vmul(15, (v4sf)a.q, t, t);
    t = __builtin_mips5900_vaddbc(11, t, t, 2, t);
    t = __builtin_mips5900_vaddbc(15, t, t, 4, t);
    return Vec4((u128)t).x();
}

static inline bool inRange(Actor *self)
{
    Target *target = func_00221644();
    return absolute(target->position.y() - self->position.y()) < self->height * 0.5f;
}

static inline void approach(Actor *self)
{
    self->near = 1;
    func_0037A788(self->pending);
    if (func_00221644())
        self->center = func_00221644()->position;
}

/* Marks the actor as touched and, when the stick points along its path and the player is level with it, starts
   its timer and takes the player's position as the center. */
extern "C" void func_006134A8(Actor *self, s32 event)
{
    if (func_0037A8AC(event))
        self->touched = 1;
    if (!self->onPath) {
        if (D_00649730.strength() > 0.1f && self->mode != 2 && func_0037A8AC(event) && inRange(self))
            approach(self);
    } else if (self->state == 1 && func_0037A6E4(&self->idleTime) > 0.5f) {
        const Pad &pad = D_00649730;
        if (pad.strength() > 0.5f) {
            Vec4 path = normalized(Vec4(func_0047DACC((self->end - self->origin).q, 0.0f)));
            if (absolute(dot(path, pad.direction())) > 0.5f && func_0037A8AC(event) && inRange(self))
                approach(self);
        }
    } else {
        self->near = 0;
        func_0037A780(self->pending);
    }
}
