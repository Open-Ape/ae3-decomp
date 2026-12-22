/* matching device: the folder adds -fno-optimize-sibling-calls, which keeps the last call before the return. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

static inline s32 equal(s128 a, s128 b) {
    m2c_ee_v4si lanes = __builtin_mips5900_pceqw((m2c_ee_v4si)a, (m2c_ee_v4si)b);
    s32 result;
    /* matching device: reduce the four lane masks to a single result. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(lanes));
    return result;
}

/* Field names in this file are inferred from their use here. */
struct Name { m2c_ee_v4si a, b; };
struct Target {
    u8 pad[0x30];
    s128 position;
};
struct Owner {
    u8 pad[0x300];
    Name motion;
    bool idle() const { return equal((s128)motion.a, 0) && equal((s128)motion.b, 0); }
};
struct Body {
    u8 pad[0x40];
    Vec position;
};
struct Thrower {
    s32 field0;
    Target *origin;
    Owner *owner;
    s32 flags;
    s32 field10;
    Body *body;
    u8 pad18[0x1C];
    void *held;
};

extern "C" {
Target *func_0030F3C0(Target *self, f32 radius);
f32 func_004748AC(Vec a, Vec b);
s128 func_00359D08(void);
void func_003172F0(void *held, s128 from, s128 to);
void func_00276780(Body *body, Name *motion);
}

static inline s128 setY(s128 point, f32 y) {
    s128 low;
    /* matching device: replace the second word while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(point));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(point, point), low);
}
static inline Vec add(Vec a, Vec b) {
    Vec r;
    r = __builtin_mips5900_vadd(15, a, b, r);
    return r;
}
static inline Vec sub(Vec a, Vec b) {
    Vec r;
    r = __builtin_mips5900_vsub(15, a, b, r);
    return r;
}
static inline Vec scale(Vec v, f32 factor) {
    Vec r;
    r = __builtin_mips5900_vmulf(15, v, factor, r);
    return r;
}
static inline Vec up() {
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return v;
}
static inline Vec normalize(Vec v) {
    Vec r;
    r = __builtin_mips5900_vmul(15, v, v, r);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, r, 1));
    r = __builtin_mips5900_vmulf(15, v, inverse, r);
    return r;
}
static inline f32 distance(Vec a, Vec b) {
    Vec d = sub(a, b);
    return __builtin_sqrtf(func_004748AC(d, d));
}
static inline bool less(f32 a, f32 b) { return a < b; }

/* Throws the held object at the nearest target, or along the given direction when there is none. The throw is
   limited to the range chosen by the flags and gets a horizontal random spread. */
extern "C" void func_00310110(Thrower *self, s128 direction) {
    f32 range = self->flags & 4 ? 160.0f : self->flags & 2 ? 50.0f : 100.0f;
    Target *target = func_0030F3C0(self->origin, 160.0f);
    Vec from = add(self->body->position, scale(up(), 8.0f));
    s128 start = (s128)from;
    s128 aim;

    if (target) {
        aim = target->position;
        s128 goal = aim;
        if (less(range, distance(from, (Vec)goal))) {
            Vec limit = add(from, scale(normalize(sub((Vec)goal, from)), range));
            aim = (s128)limit;
        }
    } else {
        Vec limit = add(from, scale((Vec)direction, range));
        aim = (s128)limit;
    }

    s128 random = func_00359D08();
    Vec offset = scale((Vec)random, 15.0f);
    s128 spread = setY((s128)offset, 0.0f);
    Vec end = add((Vec)aim, (Vec)spread);
    func_003172F0(self->held, start, (s128)end);
    self->held = 0;

    Owner *owner = self->owner;
    Name *motion = &owner->motion;
    if (!owner->idle()) func_00276780(self->body, motion);
}
