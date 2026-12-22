/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
// func_0054CA64: draws the radar. The map quad turns with the view, every registered target and every free searcher in
// range gets a blinking dot and a view cone, and the frame and a random patch of noise go on top.
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

/* matching device: the helpers have to be inlined for the register allocation to agree. */
#define FORCE_INLINE static inline __attribute__((always_inline))

struct Name {
    s128 lo, hi;
};

struct Matrix;
extern "C" void func_00441F40(Matrix *);
struct Matrix {
    Vec r[4];
};

struct Vertex {
    u32 xy, uv, color;
};
/* A textured quad as the 2D list expects it. */
struct Quad {
    u8 type, blend;
    s16 texture;
    Vertex v[4];

    void init(s32 newType, s32 newBlend, s32 newTexture)
    {
        type = newType;
        blend = newBlend;
        texture = newTexture;
    }
    void set(s32 i, s32 x, s32 y, s32 u, s32 w, u32 color)
    {
        /* matching device: step the whole quad, so the base comes first in the address. */
        Quad *q = (Quad *)((u8 *)this + i * sizeof(Vertex));
        q->v[0].color = color;
        q->v[0].uv = w << 16 | u;
        q->v[0].xy = ((u16)y + 0x8000) << 16 | ((u16)x + 0x8000);
    }
};
struct Texture {
    s16 id, pad;
};

/* The four corners of a view cone and their texture coordinates. */
struct ConeUv {
    u16 v[8];
};
struct Cone {
    s128 points[4];
    ConeUv uv;
};

struct Part {
    virtual void v0();
    virtual s32 state();
};
struct Target {
    virtual void v0();
    virtual void v1();
    virtual Part *part(s128);
    virtual s32 joint(s128, Matrix *);
    u8 pad4[0x2C];
    Vec position;
};
struct Entry {
    Name name;
    u8 pad20[0x40];
    s32 kind;
};
struct Searcher;
struct Random;

struct Radar {
    u8 pad0[0x58];
    Quad back, grid, map;
    Vec *position;
    Vec *direction;
    s32 alpha;
    s32 x, y, radius;
    f32 range;
    u8 pad110[8];
    s32 time;
    Texture frame, dot;
    u8 pad124[8];
    Texture noise;
};

extern "C" {
extern Random D_00698E48;
extern s32 D_00635480, D_00649098, D_00649DC4;
extern const s128 D_006FBE00, D_006FBE10;
extern const ConeUv D_006FBE20, D_006FBE30;
s32 func_00284178();
void func_0024CF88(s32, Texture *, s32);
void func_0024D030(s32, Quad *);
Entry *func_00235278(s32);
Target *func_0020B130(Name *);
f32 func_004748AC(Vec, Vec);
void func_002CCA30(Quad *, u16, u16, u16, u16, u16, u16, u16, u16, u32);
void func_002CC6F0(Quad *, const Matrix *, const s128 *, const u16 *, u32, s32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
f32 func_0036F548(Random *, f32, f32);
void func_002CA73C();
Searcher *func_002CA750();
s128 func_002CA770(Searcher *);
s128 func_002CA778(Searcher *);
f32 func_002CA780(Searcher *);
f32 func_002CA788(Searcher *);
s32 func_002CA790(Searcher *);
}

FORCE_INLINE s128 bits(Vec v) { return (s128)v; }
FORCE_INLINE Vec asVec(s128 q) { return (Vec)q; }

/* matching device: the absolute value as one instruction. */
FORCE_INLINE f32 absolute(f32 v)
{
    f32 r;
    asm("abs.s %0,%1" : "=f"(r) : "f"(v));
    return r;
}

FORCE_INLINE Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

FORCE_INLINE s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

FORCE_INLINE f32 low(s128 v)
{
    f32 f;
    /* matching device: read the packed low lane as a float. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

FORCE_INLINE f32 laneX(s128 v) { return low(v); }
FORCE_INLINE f32 laneZ(s128 v) { return low(m2c_ee_pcpyud(v, 0)); }

FORCE_INLINE Vec unitY()
{
    Vec v;
    /* matching device: reserve a VU destination, so every use builds its own vector. */
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

FORCE_INLINE Vec cross(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    return __builtin_mips5900_vmulbc(8, unit, unit, 1, v);
}

/* matching device: reuse the squared length for the normalized result. */
FORCE_INLINE Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* matching device: the last vector of a basis is scaled in place. */
FORCE_INLINE Vec scaledToOne(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    v = __builtin_mips5900_vmulf(15, v, inv, v);
    return v;
}

FORCE_INLINE f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return low(bits(d));
}

/* matching device: write a row as an integer quadword, so the store cannot alias a method table. */
#define ROW_BITS(m, i) (*(s128 *)&(m).r[i])

/* matching device: a macro keeps the matrix rows addressed from the stack. */
#define TRANSFORM(out, m, v) do { \
        out = __builtin_mips5900_vmulbc(15, (m).r[0], v, 1, v); \
        out = __builtin_mips5900_vmaddbc(15, out, (m).r[1], v, 2, v); \
        out = __builtin_mips5900_vmaddbc(15, out, (m).r[2], v, 4, v); \
        out = __builtin_mips5900_vmaddbc(15, out, (m).r[3], v, 8, v); \
    } while (0)

FORCE_INLINE bool isOutside(Vec offset, f32 limit)
{
    return func_004748AC(offset, offset) > limit;
}

/* The blinking dot, 3 pixels wide. */
FORCE_INLINE void drawDot(Quad *quad, f32 x, f32 y, u32 color)
{
    func_002CCA30(quad, (s32)((x - 1.5f) * 16.0f), (s32)((y - 1.5f) * 16.0f), 0x100, 0x100,
                  (s32)((x + 1.5f) * 16.0f), (s32)((y + 1.5f) * 16.0f), 0x100, 0x100, color);
    func_0024D030(21, quad);
}

/* The four corners of a cone that opens away from the dot. */
FORCE_INLINE void setCone(s128 *points, f32 length, f32 angle)
{
    f32 s = func_0036DA14(angle) * length;
    f32 c = func_0036DBF4(angle) * length;
    points[0] = pack(-s, 0.0f, -c, 0.0f);
    points[1] = pack(0.0f, 0.0f, 0.0f, 1.0f);
    points[2] = pack(0.0f, 0.0f, -length, 0.0f);
    points[3] = pack(s, 0.0f, -c, 0.0f);
}

/* The cone's color follows the state and pulses with the time. */
FORCE_INLINE u32 coneColor(s32 state, const Radar *self)
{
    f32 red = 44.0f, green = 80.0f, blue = 128.0f;
    if (state == 2) {
        red = 144.0f;
        green = 40.0f;
        blue = 20.0f;
    } else if (state == 1) {
        red = green = 88.0f;
        blue = 24.0f;
    }
    f32 pulse = absolute((f32)((self->time & 0x7F) - 64)) * 0.015625f * 0.8f + 0.2f;
    red *= pulse;
    green *= pulse;
    blue *= pulse;
    return (s32)red | (s32)green << 8 | (s32)blue << 16;
}

/* Half the height of a square on the wide display; 448 lines make the full picture. */
FORCE_INLINE s32 halfHeight(const Radar *self)
{
    return (s32)((f32)self->radius * (f32)D_00649DC4 * 0.00223214272f);
}

#ifdef VERSION_SCPS_15096
/* A square around the radar's centre. */
#define DRAW_SQUARE(quad, u0, v0, u1, v1, color) \
    func_002CCA30(quad, (self->x - self->radius) << 4, (self->y - self->radius) << 4, u0, v0, \
                  (self->x + self->radius) << 4, (self->y + self->radius) << 4, u1, v1, color)
#else
/* A square around the radar's centre; its height follows the display mode.
   matching device: a macro evaluates every argument in both branches. */
#define DRAW_SQUARE(quad, u0, v0, u1, v1, color) do { \
        if (D_00635480 == 1) { \
            func_002CCA30(quad, (self->x - self->radius) << 4, (self->y - halfHeight(self)) << 4, u0, v0, \
                          (self->x + self->radius) << 4, (self->y + halfHeight(self)) << 4, u1, v1, color); \
        } else { \
            func_002CCA30(quad, (self->x - self->radius) << 4, (self->y - self->radius) << 4, u0, v0, \
                          (self->x + self->radius) << 4, (self->y + self->radius) << 4, u1, v1, color); \
        } \
    } while (0)
#endif

extern "C" void func_0054CA64(Radar *self)
{
    if (func_00284178())
        return;
    Matrix view;
    func_00441F40(&view);
    Vec corners[4];
    Quad quad;
    Name name;
    Matrix joint;
    Cone targetCone, searcherCone;
    corners[0] = asVec(pack(-6.0f, 0.0f, -6.0f, 1.0f));
    corners[1] = asVec(pack(6.0f, 0.0f, -6.0f, 1.0f));
    corners[2] = asVec(pack(-6.0f, 0.0f, 6.0f, 1.0f));
    corners[3] = asVec(pack(6.0f, 0.0f, 6.0f, 1.0f));
    f32 limit = self->range * self->range * 2.25f;
    Vec origin = *self->position;
    func_0024CF88(21, &self->frame, 5);
    func_0024D030(21, &self->grid);
    func_0024D030(21, &self->back);
    if (self->alpha != 0x80) {
        Vec forward = normalized(*self->direction);
        view.r[2] = forward;
        Vec up = unitY();
        view.r[1] = up;
        view.r[0] = scaledToOne(cross(up, forward));
        ROW_BITS(view, 3) = pack((f32)self->x, 0.0f, (f32)self->y, 1.0f);
        for (s32 i = 0; i < 4; i++) {
            /* matching device: reload the matrix rows on every pass. */
            asm("" : : : "memory");
            Vec corner = corners[i], moved;
            TRANSFORM(moved, view, corner);
            s128 p = bits(moved);
            self->map.set(i, (s32)(laneX(p) * 16.0f), (s32)(laneZ(p) * 16.0f), i & 1 ? 0x1F0 : 8, i & 2 ? 0x1F0 : 8,
                          0x802D802D);
        }

        quad.init(5, 7, self->dot.id);
        for (s32 i = 0; i < D_00649098; i++) {
            Entry *entry = func_00235278(i);
            if (entry->kind != 1)
                continue;
            name = entry->name;
            Target *target = func_0020B130(&name);
            Vec position = target->position;
            if (isOutside(sub(position, origin), limit))
                continue;
            func_00441F40(&joint);
            s128 offset = bits(sub(position, origin));
            target->joint(D_006FBE00, &joint);
            f32 x = -(laneX(offset) / self->range) * (f32)self->radius;
            f32 y = -(laneZ(offset) / self->range) * (f32)self->radius;
            drawDot(&quad, (f32)self->x + x, (f32)self->y + y, self->time & 8 ? 0x402020A0 : 0x400000FF);
            if (absolute(dot(joint.r[2], unitY())) > 0.99f)
                continue;
            Vec up = unitY();
            view.r[1] = up;
            Vec front = normalized(joint.r[2]);
            Vec side = normalized(cross(up, front));
            view.r[0] = side;
            ROW_BITS(view, 2) = bits(scaledToOne(cross(side, up)));
            s128 key = D_006FBE10;
            ROW_BITS(view, 3) = pack((f32)self->x + x, 0.0f, (f32)self->y + y, 1.0f);
            f32 length = 80.0f;
            Part *part = target->part(key);
            f32 angle = 0.523598731f;
            s32 state = part->state();
            setCone(targetCone.points, length / self->range * (f32)self->radius, angle);
            targetCone.uv = D_006FBE20;
            func_002CC6F0(&quad, &view, targetCone.points, targetCone.uv.v, coneColor(state, self), 4);
        }
        func_002CA73C();
        while (Searcher *searcher = func_002CA750()) {
            s128 position = func_002CA770(searcher);
            s128 direction = func_002CA778(searcher);
            /* matching device: fixed registers for the two operands of the difference. */
            register Vec centre asm("vf1");
            centre = origin;
            asm("" : "=j"(centre) : "0"(centre));
            register Vec point asm("vf3");
            point = asVec(position);
            asm("" : "=j"(point) : "0"(point));
            s128 offset = bits(sub(point, centre));
            if (isOutside(sub(point, centre), limit))
                continue;
            f32 x = -(laneX(offset) / self->range) * (f32)self->radius;
            f32 y = -(laneZ(offset) / self->range) * (f32)self->radius;
            drawDot(&quad, (f32)self->x + x, (f32)self->y + y, self->time & 8 ? 0x802D60A0 : 0x80FFFFFF);
            Vec facing = asVec(direction);
            /* matching device: unitY() with the facing vector tied to its first half. */
            Vec up;
            asm("" : "=j"(up));
            up = __builtin_mips5900_vsub(13, unit, unit, up);
            asm("" : : "j"(facing), "j"(up));
            up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
            view.r[1] = up;
            Vec front = normalized(facing);
            Vec side = normalized(cross(up, front));
            view.r[0] = side;
            ROW_BITS(view, 2) = bits(scaledToOne(cross(side, up)));
            ROW_BITS(view, 3) = pack((f32)self->x + x, 0.0f, (f32)self->y + y, 1.0f);
            s32 state = func_002CA790(searcher);
            f32 length = func_002CA780(searcher) * 1.1f;
            f32 angle = func_002CA788(searcher);
            setCone(searcherCone.points, (length + 10.0f) / self->range * (f32)self->radius, angle * 0.0174532905f);
            searcherCone.uv = D_006FBE30;
            func_002CC6F0(&quad, &view, searcherCone.points, searcherCone.uv.v, coneColor(state, self), 4);
        }
        func_0024D030(21, &self->map);
    }

    quad.init(5, 1, self->frame.id);
    DRAW_SQUARE(&quad, 8, 8, 0x7F8, 0x7F8, self->alpha << 24);
    func_0024D030(21, &quad);
    quad.init(0, 6, self->noise.id);
    s32 u = (s32)(func_0036F548(&D_00698E48, 0.0f, 1.0f) * 31.0f);
    s32 v = (s32)(func_0036F548(&D_00698E48, 0.0f, 1.0f) * 31.0f);
    DRAW_SQUARE(&quad, (u << 4) + 8, (v << 4) + 8, ((u + 47) << 4) + 8, ((v + 47) << 4) + 8, 0x80206010);
    func_0024D030(21, &quad);
}
