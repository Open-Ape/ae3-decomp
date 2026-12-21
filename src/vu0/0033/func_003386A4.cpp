/* matching device: VU0 registers hold the scaled direction and the dot products. */
#include "common.h"
#include "m2c_ee_packed.h"

namespace {
typedef float Vec __attribute__((vector_size(16)));
struct Name { s128 a, b; };
struct Handle { u16 id, generation; };
struct Effect { u8 pad[0x40]; Name name; };
struct Body {
    u8 pad[0x48C];
    s32 flags;
    u8 pad490[0x3B0];
    s32 mode;
};
struct Owner { u8 pad[0x6C]; Body *body; };
struct Heading {
    Vec direction;
    s32 state, count;
    f32 pad[2], speed, current, target;
};
struct Motion { Vec pad, velocity; };
/* The owner chain, velocity and effect name are inferred from their uses. */
struct Action {
    u8 pad[0x58];
    Owner *owner;
    u8 pad5C[0x84];
    s128 position;
    u8 padF0[0x2C];
    f32 height;
    u8 pad120[0x80];
    Heading heading;
    u8 pad1D0[0xF0];
    Motion motion;
    u8 pad2E0[0xC0];
    Vec direction;
    u8 pad3B0[0x38];
    s32 mode, pad3EC, delay, pad3F4;
    u8 active, pad3F9[7];
    Effect *effect;
    u8 pad404[0x2C];
    s32 fast;
};

static inline f32 dot(Vec a, Vec b)
{
    Vec p = __builtin_mips5900_vmul(15, a, b, a);
    p = __builtin_mips5900_vaddbc(11, p, p, 2, p);
    p = __builtin_mips5900_vaddbc(15, p, p, 4, p);
    f32 result;
    /* matching device: extract the low word of the XYZ reduction. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(p));
    return result;
}

static inline s128 setY(s128 pos, f32 y)
{
    /* matching device: finish the first name load before splitting the position. */
    asm("" : "+r"(pos));
    s128 lo;
    /* matching device: insert Y between the original X and the high pair. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(pos));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(pos, pos), lo);
}
}

extern "C" {
extern const f32 D_0070F2D0;
extern const f32 D_0070F2A8;
extern const f32 D_0070F2AC;
extern const f32 D_0070F2B0;
extern const f32 D_0070F2B4;
extern const f32 D_0070F2B8;
extern const f32 D_0070F2BC;
extern void *D_00697214;
extern u8 D_00698E48[];
extern s8 D_00741E40;
extern f32 D_00741E48;
void *func_0020BA94();
void *func_0032176C();
s32 func_003439A0(Body *, s32);
void func_00344798(Body *);
s128 func_0034526C(Body *);
void func_00355A50(Heading *, s128, f32);
f32 func_0034522C(Body *);
void func_00331B0C(Motion *, s128, f32);
void func_00338FF8(Action *);
f32 func_0036F4D4(void *);
void func_00165578(Handle *, const Name *, s128);
f32 func_0036DBF4(f32);
void func_00331BC4(Motion *, s128);
void func_003389B8(Action *);

void func_003386A4(Action *self)
{
    Body *body = self->owner->body;
    if (!D_00697214)
        return;
    if (self->delay > 0) {
        --self->delay;
        return;
    }

    /* matching device: keep the two addresses in t6 and t7 through mode selection. */
    register const f32 *gainPtr asm("t6");
    register const f32 *limitPtr asm("t7");
    if (self->mode == 2) {
        gainPtr = &D_0070F2A8;
        limitPtr = &D_0070F2AC;
    } else if (self->mode == 3) {
        gainPtr = &D_0070F2B0;
        limitPtr = &D_0070F2B4;
    } else {
        gainPtr = &D_0070F2B8;
        limitPtr = &D_0070F2BC;
    }

    /* matching device: share the two constant loads across all three cases. */
    asm("" : "+r"(gainPtr), "+r"(limitPtr));
    f32 gain = *gainPtr;
    f32 limit = *limitPtr;
    void *current = func_0020BA94();
    s32 same = current == func_0032176C();
    if (func_003439A0(body, 4) && body->mode != 1 && (same || !(body->flags & 0x1000))) {
        s32 active = 1;
        func_00344798(body);
        self->direction = (Vec)func_0034526C(body);
        func_00355A50(&self->heading, (s128)self->direction, 16.7551575f);
        Vec dir = self->direction;
        f32 weight = func_0034522C(body);
        f32 amount = weight * gain;
        /* matching device: broadcast the gain from vf1. */
        register Vec scale asm("vf1") = __builtin_mips5900_vpromotef(amount);
        Vec step = __builtin_mips5900_vmulbc(15, dir, scale, 1, scale);
        /* matching device: keep the operands live so the result reuses the scale register. */
        asm("" : "+j"(step) : "j"(dir), "f"(weight), "f"(gain));
        func_00331B0C(&self->motion, (s128)step, limit);
        self->active = active;
        func_00338FF8(self);
        if (self->effect && func_0036F4D4(D_00698E48) < 0.25f) {
            Name *name = &self->effect->name;
            if (name && *(s8 *)name) {
                Handle handle;
                Name copy = self->effect->name;
                func_00165578(&handle, &copy, setY(self->position, self->height));
            }
        }
    } else {
        func_003389B8(self);
        self->heading.count = 0;
        self->heading.target = self->heading.speed;
        self->heading.current = self->heading.speed;
        self->heading.state = 0;
    }

    if (!D_00741E40) {
        D_00741E48 = func_0036DBF4(0.139626324f);
        D_00741E40 = 1;
    }
    if (dot(self->direction, self->heading.direction) < D_00741E48) {
        f32 weight = func_0034522C(body);
        /* matching device: load the lower bound through t7 before the upper bound uses t6. */
        register const f32 *boundPtr asm("t7") = &D_0070F2D0;
        asm("" : "+r"(boundPtr));
        /* matching device: release f1 after the maximum so the factor can reuse it. */
        register f32 bound asm("$f1") = *boundPtr;
        asm("" : "+f"(bound));
        f32 lower = weight >? bound;
        f32 y = 1.0f;
        /* matching device: reuse f1 for the scale after clamping the lower bound. */
        register f32 factor asm("$f1") = 0.8f;
        /* matching device: clear the W lane after loading the factor. */
        s32 zero;
        asm("daddu %0,$0,$0" : "=r"(zero) : "f"(factor));
        /* matching device: finish setting up the lanes before the upper clamp. */
        asm("" : "+f"(lower) : "f"(factor), "r"(zero));
        f32 scale = (lower <? y) * factor;
        s128 zw;
        /* matching device: pack ZW separately so X remains available. */
        asm("ppacw %0,%1,%2" : "=&r"(zw) : "r"(zero), "r"(scale));
        /* matching device: transfer Y after packing ZW. */
        register s32 bits asm("t6");
        asm("mfc1 %0,%1" : "=r"(bits) : "f"(y), "r"(zw));
        s128 xy;
        /* matching device: reuse the X register for the low pair. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(bits), "0"(scale));
        func_00331BC4(&self->motion, m2c_ee_ppacw(zw, xy));
    }
    Vec v = self->motion.velocity;
    self->fast = __builtin_sqrtf(dot(v, v)) >= limit * 0.5f;
}
}
