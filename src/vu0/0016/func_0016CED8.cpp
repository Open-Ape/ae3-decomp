/* func_0016CED8: draws one emitter sprite. The curves give its size and color at time u; the quad is drawn at the
   point from func_001673F8 with the rotation from func_00167618. Field names are guesses. */
/* matching device: -mvu0-use-vf1-vf31 as in the other emitter functions. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Matrix {
    v4si r[4];
    Matrix();
};

namespace EmitterSprite {

typedef long long v2di __attribute__((vector_size(16)));

static inline f32 getX(v4si v)
{
    f32 f;
    /* matching device: extract the low word into a general register */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* matching device: the word passes through an integer before it becomes a float. */
static inline f32 low(v4si v)
{
    union { s32 i; f32 f; } u;
    s32 word;
    asm("sll %0,%1,0" : "=r"(word) : "r"(v));
    u.i = word;
    return u.f;
}
static inline v4si high(v4si v) { return (v4si)__builtin_mips5900_pcpyud((v2di)v, (v2di)(__int128_t)0); }
static inline f32 getY(v4si v) { return low(__builtin_mips5900_prot3w(v)); }
static inline f32 getZ(v4si v) { return low(high(v)); }
static inline f32 getW(v4si v) { return low(__builtin_mips5900_prot3w(high(v))); }

/* matching device: pack four floats in general registers; the upper pair is held as a 128-bit integer. */
static inline v4si vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw((v4si)zw, xy);
}

/* matching device: pack W = 1 beside Z in a general register, keeping XYZ. */
static inline v4si point(v4si v)
{
    v4si zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(1.0f), "r"(v));
    return (v4si)__builtin_mips5900_pcpyld((v2di)__builtin_mips5900_prot3w(zw), (v2di)v);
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
    v4si base, delta;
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

struct Material {
    u8 pad[0x31B];
    u8 index;
    u8 pad31C[8];
    s32 id;
};

struct Settings {
    u8 pad[0x54];
    f32 intensity;
};

struct Parent {
    u8 pad[0x50];
    Material material;
};

struct Target {
    Settings *settings;
    Parent *parent;
    s32 state;
    f32 scale;
};

struct Quads {
    v4si *corners;
    s32 id;
    void *data;
    s32 count;
    v4si *colors;
    s32 index;
    f32 intensity;
};

struct Renderer {
    void (**vtable)();
    u8 pad4[0x4C];
    Matrix view;
    u8 pad90[0x88];
    s32 drawn;

    void draw(Quads *quads, v4si *matrix)
    {
        ((void (*)(Renderer *, Quads *, v4si *))vtable[8])(this, quads, matrix);
        ++drawn;
    }
};

extern "C" {
extern Renderer *D_0063D568;
f32 func_0044C39C(v4si);
f32 func_0044C3A8(v4si);
f32 func_0044C3B8(v4si);
f32 func_0049E974(v4si);
void func_00167618(Emitter *, Matrix *, f32);
v4si func_001673F8(Emitter *, Target *, f32);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

extern "C" void func_0016CED8(Emitter *self, Target *target, f32 u)
{
    Material *material = &target->parent->material;
    f32 size = self->sizeCurve->eval(u, self->size, self->sizeDelta) * self->radius;
    f32 side = size * target->scale * 0.5f;

    Matrix rotation;
    func_00167618(self, &rotation, u);
    Renderer *view = D_0063D568;
    Matrix combined;
    func_00441F70(&combined, &view->view, &rotation);
    f32 intensity = -size * target->settings->intensity;

    ColorTrack *track = &self->color;
    f32 r = self->color.curves[0].eval(u, getX(self->color.base), func_0044C39C(self->color.delta));
    f32 delta = func_0044C3A8(track->delta);
    f32 g = func_0049DAC0(&track->curves[1], u, getY(track->base), delta);
    delta = func_0044C3B8(track->delta);
    f32 b = func_0049DAC0(&track->curves[2], u, getZ(track->base), delta);
    delta = func_0049E974(track->delta);
    f32 a = func_0049DAC0(&track->curves[3], u, getW(track->base), delta);

    v4si corners[4], matrix[4];
    Quads quads;
    v4si sample[1], colors[1];
    sample[0] = vec4(r, g, b, a);
    v4si color = sample[0];
    /* matching device: both stores use the one packed value. */
    asm("" : "+r"(color));
    colors[0] = color;

    /* An empty countdown, probably the constructor loop of the four corners. */
    for (s32 i = 3; i != -1; --i) {}
    corners[0] = vec4(-side, side, 0.0f, 1.0f);
    corners[1] = vec4(-side, -side, 0.0f, 1.0f);
    corners[2] = vec4(side, side, 0.0f, 1.0f);
    corners[3] = vec4(side, -side, 0.0f, 1.0f);
    __builtin_memcpy(matrix, &combined, sizeof(matrix));
    matrix[3] = point(func_001673F8(self, target, u));

    Renderer *renderer = D_0063D568;
    /* Both fields are read before the stores: index is a byte, which may alias the draw record. */
    s32 index = material->index;
    s32 id = material->id;
    quads.corners = corners;
    quads.id = id;
    quads.data = self->data;
    quads.count = 1;
    quads.colors = colors;
    quads.index = index;
    quads.intensity = intensity;
    renderer->draw(&quads, matrix);
}

} // namespace EmitterSprite
