#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
typedef float Vec __attribute__((vector_size(16)));

/* Inferred from the state dispatch and the saved position and velocity updates. */
struct Actor {
    u8 gap[0x60];
    s32 state;
    u8 gap64[8];
    f32 delay;
    u8 gap70[4];
    s32 pending;
    u8 blocked;
    u8 gap79[3];
    f32 fade;
    u8 gap80[0x60];
    u8 *model;
    u8 gapE4[12];
    s128 position, direction;
    u8 gap110[0x90];
    bool trailing;
    u8 gap1A1[2];
    u8 resting;
    u8 gap1A4[0x3CC];
    f32 duration;
    u8 gap574[0x7C];
    u8 *effects;
    u8 gap5F4[0xBC];
    s128 origin;
    f32 remaining;
    s128 target;
    Vec velocity;
    u8 gap6F0[0xC90];
    u8 panel[0x24];
    u8 aiming, turned;
    u8 gap13A6[0x1A];
    s128 goal, heading;
};

struct Matrix {
    s128 x, y, z, w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

extern "C" {
void func_00441F40(Matrix *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_004748AC(Vec, Vec);
}

static inline Matrix yaw(f32 angle)
{
    Matrix m;
    func_00441F40(&m);
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    s128 x = m2c_ee_vec4_bits(c, 0.0f, -s, 0.0f);
    s128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    return Matrix(m);
}

static inline Vec operator*(const Matrix &m, Vec v)
{
    s128 x = m.x, y = m.y, z = m.z, w = m.w;
    Vec r = __builtin_mips5900_vmulbc(15, (Vec)x, v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)y, v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)z, v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, (Vec)w, v, 8, v);
}

static inline f32 distance(s128 a, s128 b)
{
    Vec d = __builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a);
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    /* matching device: extract the low word of the VU sum. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(d));
    return __builtin_sqrtf(x);
}

static inline s32 same(s128 a, s128 b)
{
    s128 eq = m2c_ee_pceqw(a, b);
    s32 result;
    /* matching device: reduce the four comparison lanes to one flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(eq));
    return result;
}

/* matching device: X and Y are packed before Z and W, the reverse of the shared vector helper. */
static inline s128 packLow(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline void startMove(Actor *p, s128 target)
{
    /* matching device: copy the position as a vector so it stays in a VU register. */
    Vec from = *(Vec *)&p->position;
    *(Vec *)&p->origin = from;
    p->target = target;
    p->remaining = 0.0f;
    f32 duration = p->duration;
    Vec d;
    d = __builtin_mips5900_vsub(15, from, (Vec)target, d);
    p->remaining = __builtin_sqrtf(func_004748AC(d, d)) / duration;
    Vec delta = __builtin_mips5900_vsub(15, (Vec)target, (Vec)p->origin, (Vec)target);
    p->velocity = __builtin_mips5900_vmulf(15, delta, 1.0f / p->remaining, delta);
}

static inline s128 ahead(Actor *p)
{
    Vec v = (Vec)p->position;
    v = __builtin_mips5900_vadd(15, v, (Vec)m2c_ee_vec4_bits(0.0f, 20.0f, 0.0f, 0.0f), v);
    Vec d = (Vec)p->direction;
    d = __builtin_mips5900_vmulf(15, d, 5.0f, d);
    return (s128)__builtin_mips5900_vadd(15, v, d, v);
}

extern "C" {
s32 func_00112CC4();
void func_00472EFC(Actor *);
void func_001043E8(Actor *, s32, u8);
void func_00104470(Actor *, s32);
f32 func_001044B8(Actor *, s32);
s128 func_001063BC(s128);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
s128 func_001063EC(s128, s128);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
s128 func_001066C0(s128, s128, f32);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
f32 func_00106E84(s128, s128);
/* matching device: the quadword type here differs from the definition; the register use is the same. */
f32 func_00107000(s128, s128);
void func_0010A73C(void *, s32);
void func_0010A744(void *, s32);
void func_0010CD14(void *);
void func_0010CD64(void *, f32);
void func_0010D080(void *, s128);
void func_0010D090(void *, s128);
void func_0010D0BC(void *, s128);
/* matching device: the definition uses other argument or result types; the register use is the same. */
s32 func_0010E7F0(u8 *, const char *);
void func_0010EFE0(u8 *, const char *);
/* matching device: the definition uses other argument or result types; the register use is the same. */
s32 func_0047439C(Actor *, s32);
/* matching device: the definition uses other argument or result types; the register use is the same. */
s128 func_004745E0(Actor *);
extern const char D_006BE3C8[], D_006BE650[], D_006BE668[], D_006BE680[], D_006BE850[], D_006BE878[];
extern s32 D_0072C708;

/* matching device: -fno-optimize-sibling-calls keeps the common return. */
void func_0047278C(Actor *p)
{
    if (func_00112CC4() == 2) {
        func_00472EFC(p);
        return;
    }
    s32 state = -1;
    if (!p->blocked && !(p->delay > 0.0f))
        state = p->state;
    switch (state) {
    case 0: {
        func_0010EFE0(p->model, D_006BE3C8);
        s128 goal = func_004745E0(p);
        p->goal = goal;
        if (distance(goal, p->position) <= 4.0f) {
            func_001043E8(p, func_0047439C(p, 0), 1);
        } else {
            p->heading = func_001063EC(p->position, goal);
            while (func_00107000(p->direction, p->heading) <= -0.998f) {
                Vec turned = yaw(0.01f) * (Vec)p->direction;
                p->direction = (s128)turned;
            }
            /* matching device: a named zero is set before the heading call and kept across it. */
            f32 zero = 0.0f;
            func_00106E84(p->direction, p->heading);
            func_00104470(p, 1);
            func_0010D080(p->effects + 0x1C0, packLow(zero, 3000.0f, zero, zero));
            p->resting = 0;
            func_0010A73C(p->panel, 0);
            func_0010A744(p->panel, 0);
            p->aiming = 0;
            p->turned = 1;
        }
        break;
    }
    case 1:
        p->direction = func_001066C0(p->direction, p->heading, 10.0f);
        if (func_001044B8(p, 1) > 0.5f) {
            startMove(p, p->goal);
            func_00104470(p, 1);
            func_0010A73C(p->panel, 0);
            func_0010A744(p->panel, 0);
            p->aiming = 0;
            p->turned = 0;
        }
        break;
    case 2: {
        f32 time = 0.2f;
        func_0010EFE0(p->model, D_006BE650);
        func_00104470(p, 1);
        D_0072C708 = 0;
        p->trailing = true;
        func_0010D080(p->effects + 0xE0, ahead(p));
        func_0010D0BC(p->effects + 0xE0, m2c_ee_vec4_bits(0.0f, -1.0f, 0.0f, 0.0f));
        func_0010D090(p->effects + 0xE0, packLow(2.0f, 2.0f, 2.0f, 0.0f));
        func_0010CD64(p->effects + 0xE0, time);
        func_0010D080(p->effects + 0x1C0, p->position);
        func_0010CD64(p->effects + 0x1C0, time);
        func_0010CD64(p->effects + 0x23B0, time);
        func_0010A73C(p->panel, 1);
        func_0010A744(p->panel, 0);
        p->fade = 1.0f;
        break;
    }
    case 3:
        if (func_001044B8(p, 1) > 0.3f)
            p->position = p->origin;
        else
            startMove(p, p->goal);
        if (func_0010E7F0(p->model, 0)) {
            if (same(p->position, p->goal)) {
                p->trailing = false;
                func_00104470(p, 1);
                func_0010EFE0(p->model, D_006BE680);
                p->resting = 0;
                p->pending = 0;
                p->blocked = 1;
            } else {
                func_0010EFE0(p->model, D_006BE668);
                func_0010D080(p->effects + 0xE0, ahead(p));
                func_0010D0BC(p->effects + 0xE0, m2c_ee_vec4_bits(0.0f, -1.0f, 0.0f, 0.0f));
                func_0010D090(p->effects + 0xE0, packLow(2.0f, 2.0f, 2.0f, 0.0f));
                func_0010CD14(p->effects + 0xE0);
                func_0010D080(p->effects + 0x1C0, p->position);
                func_0010CD14(p->effects + 0x1C0);
                func_0010CD14(p->effects + 0x23B0);
                p->resting = 1;
            }
        }
        break;
    case 4:
        func_0010A73C(p->panel, 1);
        func_0010A744(p->panel, 1);
        if (func_00106E84(p->direction, func_001063BC(p->position)) > 0.0f)
            func_0010EFE0(p->model, D_006BE850);
        else
            func_0010EFE0(p->model, D_006BE878);
        func_00104470(p, 1);
        break;
    case 5:
        p->direction = func_001066C0(p->direction, func_001063BC(p->position), 10.0f);
        if (func_001044B8(p, 1) > 0.5f)
            func_00104470(p, 1);
        break;
    case 6:
        func_001043E8(p, func_0047439C(p, 0), 1);
        break;
    }
}
}
