#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* Inferred from state dispatch and the saved position and velocity updates. */
struct Actor {
    u8 gap[0x60];
    s32 state;
    u8 gap64[8];
    f32 delay;
    u8 gap70[4];
    s32 pending;
    u8 blocked;
    u8 gap79[0x67];
    u8 *model;
    u8 gapE4[12];
    s128 position, direction;
    u8 gap110[0x5A0];
    s128 saved;
    f32 remaining;
    s128 target;
    Vec velocity;
    u8 gap6F0[0xC90];
    u8 panel[0x10];
};

static inline s128 destination()
{
    return m2c_ee_vec4_bits(0.0f, 0.0f, 110.0f, 0.0f);
}

/* matching device: -mvu0-use-vf1-vf31 enables the VU dot product and scale. */
static inline f32 distanceToTarget(s128 position)
{
    Vec d = __builtin_mips5900_vsub(15, (Vec)destination(), (Vec)position, (Vec)position);
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    /* matching device: extract the low word of the VU sum. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(d));
    return __builtin_sqrtf(x);
}

static inline s32 different(s128 a, s128 b)
{
    s128 eq = m2c_ee_pceqw(a, b);
    s32 result;
    /* matching device: reduce the four comparison lanes to one flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltu %0,$0,%0" : "=r"(result) : "r"(eq));
    return result;
}

extern "C" {
void func_001043E8(Actor *, s32, u8);
void func_00104470(Actor *, s32);
f32 func_001044B8(Actor *, s32);
s128 func_001063BC(s128);
Vec func_001066C0(Vec, Vec, f32);
f32 func_00106E84(s128, s128);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010EFE0(u8 *, const char *);
s32 func_0047439C(Actor *, s32);
extern const char D_006BE878[], D_006BE698[], D_006BE850[];

/* matching device: -fno-optimize-sibling-calls keeps the common return. */
void func_00472EFC(Actor *p)
{
    s32 state = -1;
    if (!p->blocked && !(p->delay > 0.0f))
        state = p->state;
    switch (state) {
    case 0:
        if (distanceToTarget(p->position) < 15.0f) {
            func_001043E8(p, func_0047439C(p, 0), 1);
        } else {
            func_0010EFE0(p->model, D_006BE878);
            func_00104470(p, 1);
            func_0010A73C(p->panel, 0);
            func_0010A744(p->panel, 0);
        }
        break;
    case 1:
        p->direction = (s128)func_001066C0((Vec)p->direction,
                                              (Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 0.0f), 10.0f);
        if (func_001044B8(p, 1) > 0.5f) {
            p->saved = p->position;
            p->remaining = 0.0f;
            func_0010EFE0(p->model, D_006BE698);
            func_00104470(p, 1);
            p->delay = 0.3f;
        }
        break;
    case 2: {
        s128 target = destination();
        p->target = target;
        p->remaining = 0.5f;
        Vec delta = __builtin_mips5900_vsub(15, (Vec)target, (Vec)p->saved, (Vec)target);
        p->velocity = __builtin_mips5900_vmulf(15, delta, 2.0f, delta);
        func_00104470(p, 1);
        break;
    }
    case 3:
        if (different(p->saved, destination())) {
            p->position = p->saved;
        } else {
            func_00104470(p, 1);
            p->pending = 0;
            p->blocked = 1;
        }
        break;
    case 4:
        if (func_00106E84(p->direction, func_001063BC(p->position)) > 0.0f)
            func_0010EFE0(p->model, D_006BE850);
        else
            func_0010EFE0(p->model, D_006BE878);
        func_00104470(p, 1);
        break;
    case 5:
        p->direction = (s128)func_001066C0((Vec)p->direction, (Vec)func_001063BC(p->position), 10.0f);
        if (func_001044B8(p, 1) > 0.5f)
            func_00104470(p, 1);
        break;
    case 6:
        func_001043E8(p, func_0047439C(p, 0), 1);
        break;
    }
}
}
