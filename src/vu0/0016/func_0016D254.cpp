/* func_0016D254: draws one emitter sprite that lies in the plane of its movement. The curves give its size and color
   at time u; the unit quad is scaled, rotated by func_00167794 and placed by func_001670CC. Field names are guesses. */
/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins. */
#include "common.h"

struct Matrix {
    s128 r[4];
    Matrix();
};

namespace FlatSprite {

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline f32 getX(Words v)
{
    f32 f;
    /* matching device: extract the low word into a general register. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline u128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 zw, xy;
    /* matching device: pack the scalar words of each half directly. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

struct Curve;
extern "C" f32 func_0049DAC0(Curve *curve, f32 t, f32 base, f32 delta);

struct Curve {
    f32 (*fn)(f32);
    u8 reverse, invert;

    f32 eval(f32 t, f32 base, f32 delta)
    {
        if (reverse)
            t = 1.0f - t;
        f32 v = fn(t);
        f32 k;
        if (invert)
            k = 1.0f - v;
        else
            k = v;
        return base + delta * k;
    }
};

struct ColorTrack {
    Words base, delta;
    Curve *curves;
};

struct Emitter {
    u8 pad[0x14];
    f32 radius;
    u8 pad18[0x88];
    u8 data[0x4C];
    f32 size, sizeDelta;
    Curve *sizeCurve;
    u8 padF8[0x18];
    ColorTrack color;
};

struct Settings {
    u8 pad[0x54];
    f32 intensity;
};

struct Parent {
    u8 pad[0x36B];
    u8 index;
    u8 pad36C[8];
    s32 id;
};

struct Target {
    Settings *settings;
    Parent *parent;
    s32 state;
    f32 scale;
};

/* The const member is part of the match: the compiler treats its store as unchanging memory, which puts the
   data store before the corners store. */
struct Quads {
    s128 *corners;
    s32 id;
    void *const data;
    s32 count;
    s128 *colors;
    s32 index;
    f32 intensity;
    Quads(s128 *colors, f32 intensity, s32 index, s128 *corners, s32 id, s32 count, void *data)
        : corners(corners), id(id), data(data), count(count), colors(colors), index(index), intensity(intensity) {}
};
/* Stack slot of the record. It comes before the colors, which the record points to. */
struct QuadsSlot { s128 row[2]; };

struct Renderer {
    void (**vtable)();
    u8 pad4[0x114];
    s32 drawn;

    void draw(Quads *quads, Matrix *matrix)
    {
        ((void (*)(Renderer *, Quads *, Matrix *))vtable[8])(this, quads, matrix);
        ++drawn;
    }
};

extern "C" {
extern Renderer *D_0063D568;
extern char D_00731EB0;
extern s128 D_00731EC0[4];
f32 func_0044C39C(Words);
f32 func_0044C3A8(Words);
f32 func_0044C3B8(Words);
f32 func_0049E974(Words);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_00167794(Emitter *, Matrix *, f32);
void func_001670CC(Emitter *, Target *, Matrix *, f32);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

} // namespace FlatSprite

inline void *operator new(__SIZE_TYPE__, FlatSprite::QuadsSlot *slot) { return slot; }

namespace FlatSprite {

extern "C" void func_0016D254(Emitter *self, Target *target, f32 u)
{
    Matrix matrix;
    func_00167794(self, &matrix, u);
    f32 size = self->sizeCurve->eval(u, self->size, self->sizeDelta) * self->radius;

    Matrix scaling;
    /* matching device: fixed register for the scale vector. */
    register Vec s asm("vf1") = (Vec)vec4(size, size, size, 0.0f);
    Vec v2 = __builtin_mips5900_vsub(11, s, s, s);
    Vec v1 = __builtin_mips5900_vsub(13, s, s, s);
    Vec v0 = __builtin_mips5900_vsub(14, s, s, s);
    scaling.r[0] = (s128)v0;
    scaling.r[1] = (s128)v1;
    scaling.r[2] = (s128)v2;
    scaling.r[3] = (s128)unit;
    func_00441F70(&matrix, &scaling, &matrix);
    Matrix place;
    func_001670CC(self, target, &place, u);
    Matrix combined;
    func_00441F70(&combined, &place, &matrix);
    matrix = combined;

    if (!D_00731EB0) {
        s128 *corner = D_00731EC0;
        corner[0] = vec4(1.0f, 0.0f, -1.0f, 1.0f);
        corner[1] = vec4(1.0f, 0.0f, 1.0f, 1.0f);
        corner[2] = vec4(-1.0f, 0.0f, -1.0f, 1.0f);
        corner[3] = vec4(-1.0f, 0.0f, 1.0f, 1.0f);
        D_00731EB0 = 1;
    }

    f32 intensity = -size * target->settings->intensity;
    ColorTrack *track = &self->color;
    f32 r = self->color.curves[0].eval(u, getX(self->color.base), func_0044C39C(self->color.delta));
    f32 dg = func_0044C3A8(track->delta);
    f32 g = func_0049DAC0(&track->curves[1], u, func_0044C3A8(track->base), dg);
    f32 db = func_0044C3B8(track->delta);
    f32 b = func_0049DAC0(&track->curves[2], u, func_0044C3B8(track->base), db);
    f32 da = func_0049E974(track->delta);
    f32 a = func_0049DAC0(&track->curves[3], u, func_0049E974(track->base), da);

    QuadsSlot slot;
    s128 sample[1], colors[1];
    s128 color = func_0044BD3C(r, g, b, a);
    Parent *parent = target->parent;
    s32 id = parent->id;
    /* matching device: no code. The color is stored after the parent is read. */
    asm("" : "=r"(color) : "0"(color), "r"(parent));
    colors[0] = color;
    sample[0] = color;
    u8 index = parent->index;
    Quads *quads = new (&slot) Quads(colors, intensity, index, D_00731EC0, id, 1, self->data);
    Renderer *renderer = D_0063D568;
    renderer->draw(quads, &matrix);
}

} // namespace FlatSprite
