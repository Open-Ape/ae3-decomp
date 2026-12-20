#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the matrix and offset products. */
typedef float Vec __attribute__((vector_size(16)));

namespace {

/* Inferred from the landing, position and effect calls. */
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Effect { u8 pad[4]; s32 delay; };
struct Body {
    u8 pad[0x10];
    f32 x, y;
    u8 pad18[8];
    s128 position, previous, next;
    f32 velocity, acceleration;
    u8 pad58[4];
    f32 height, oldHeight, nextHeight;
    u8 pad68[0x298];
    u128 landing;
    u8 pad310[0x20];
    f32 distance;
    u8 pad334[0x9C];
    Body *sound;
    u8 pad3D4[0x54C];
    s128 offset;
};
struct Action {
    u8 pad[0x20];
    Body *body;
    u8 pad24[12];
    Vec origin;
    u8 pad40[0x16C];
    s32 timer;
    u8 pad1B0[0x10];
    Vec direction;
};

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the second word without converting the scalar. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

struct Matrix { s128 row[4]; };

}

extern "C" {
void func_00441F40(void *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);

extern const char D_0070AFA0[], D_0070AFB0[], D_0070AFC8[];
extern u32 D_00698E48;
void func_003555C4(u8 *);
u128 func_0047DACC(u128, f32);
f32 func_0044C3A8(Vec);
void func_00349B50(Body **, const char *);
void func_0020C0F8(f32, f32, f32, f32);
f32 func_0036F548(void *, f32, f32);
void func_0035AB88(Name *, const char *);
void *func_00165518(void *, s128 *, s128, s128);
void *func_001652F0(u16 *);
s32 func_0036F508(void *, s32, s32);
void func_00168838(f32, f32);
void func_00168888(f32, f32);

/* matching device: inline the rotation to preserve the two matrix slots. */
static inline __attribute__((always_inline)) Vec rotateDirection(Action *self, f32 angle)
{
    /* matching device: retain both rotation copies and use the live rows for the product. */
    Matrix m, local;
    func_00441F40(&local);
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    s128 xy = m2c_ee_ppacw_bits(0.0f, c);
    s128 zw = m2c_ee_ppacw_bits(0.0f, -s);
    s128 x = m2c_ee_ppacw(zw, xy);
    s128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    local.row[0] = x;
    local.row[1] = y;
    local.row[2] = z;
    local.row[3] = w;
    m = local;
    Vec v = self->direction;
    Vec t = __builtin_mips5900_vmulbc(15, (Vec)x, v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)y, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)z, v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)w, v, 8, v);
}

void func_0058A668(Action *self)
{
    Body *body = self->body;
    if (--self->timer == 0) {
        func_003555C4((u8 *)&body->x);
        if (body->distance < 10.0f) {
            u128 landing = body->landing;
            s128 flat = func_0047DACC(landing, 0.0f);
            body->position = flat;
            body->next = flat;
            body->previous = flat;
            body->x = body->y = 0.0f;
            f32 h = func_0044C3A8((Vec)landing);
            body->height = h;
            body->nextHeight = h;
            body->velocity = body->acceleration = 0.0f;
            body->oldHeight = h;
        }
        func_00349B50(&body->sound, D_0070AFA0);
        func_0020C0F8(-0.6f, 4.0f, 0.5f, 0.0f);
        f32 scale = func_0036F548(&D_00698E48, 0.6f, 0.8f);
        Handle handle;
        Name name;
        func_0035AB88(&name, D_0070AFB0);
        s128 pos = setY(body->position, body->height);
        s128 xy = m2c_ee_ppacw_bits(scale, scale);
        s128 zw = m2c_ee_ppacw_bits(0.0f, scale);
        s128 size = m2c_ee_ppacw(zw, xy);
        func_00165518(&handle, &name.lo, pos, size);

        for (s32 i = 0; i < 3; ++i) {
            f32 angle = func_0036F548(&D_00698E48, -0.34906581f, 0.34906581f);
            Vec dir = rotateDirection(self, angle);
            Vec origin = self->origin;
            f32 distance = i * 20 + func_0036F548(&D_00698E48, 20.0f, 30.0f);
            /* matching device: keep the scaled direction in vf2 for the addition. */
            register Vec offset asm("vf2") = __builtin_mips5900_vmulf(15, dir, distance, dir);
            /* matching device: load the origin into vf3 so the sum reuses vf2. */
            register Vec source asm("vf3") = origin;
            Vec point = __builtin_mips5900_vadd(15, source, offset, origin);
            f32 radius = func_0036F548(&D_00698E48, 0.3f, 0.6f);
            func_0035AB88(&name, D_0070AFC8);
            s128 extent = m2c_ee_vec4_bits(radius, radius * 12.0f, radius, 0.0f);
            func_00165518(&handle, &name.lo, (s128)point, extent);
            Effect *entry = (Effect *)func_001652F0(&handle.id);
            entry->delay = i * 8 + func_0036F508(&D_00698E48, 0, 5);
        }
        func_00168838(0.5f, func_0036F548(&D_00698E48, 0.0f, 0.6f));
        func_00168888(1.01f, 1.03f);
    }
    body->offset = 0;
}
}
