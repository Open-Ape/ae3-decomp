/* matching device: -mvu0-use-vf1-vf31 for the VU0 builtins. */
#include "common.h"

namespace EmitterVisibility {

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* The rows are 128-bit integers, so a matrix copy and the later row reads share one load per row. */
struct Matrix { u128 r[4]; };

struct Camera {
    u8 pad[0x90];
    Matrix projection, viewProjection;
};

struct Settings {
    u8 pad[0xC8];
    f32 radius, height;
    u8 padD0[8];
    f32 fadeSize;
};

struct Emitter {
    Matrix matrix;
    u8 pad40[0x50];
    v4sf scale;
    f32 maxScale;
    u8 padA4[0x78];
    Settings *settings;
    u8 pad120[8];
    s32 mode;
    f32 size, fade;
    u8 pad134[9];
    u8 unclipped;
};

extern "C" Camera *D_0063D568;

static inline f32 low(v4si v)
{
    f32 f;
    /* matching device: extract the low word into a general register */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline v4si high(v2di v) { return (v4si)__builtin_mips5900_pcpyud(v, (v2di)(__int128_t)0); }
static inline f32 getX(v4sf v) { return low((v4si)v); }
static inline f32 getY(v4sf v) { return low(__builtin_mips5900_prot3w((v4si)v)); }
/* matching device: Z is read through the integer vector type, which keeps its high half apart from the one W uses. */
static inline f32 getZ(v4si v) { return low(high((v2di)v)); }
static inline f32 getW(v4sf v) { return low(__builtin_mips5900_prot3w(high((v2di)v))); }

/* matching device: pack four floats in general registers. */
static inline v4sf vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (v4sf)__builtin_mips5900_ppacw(zw, xy);
}

/* matching device: pack W = 1 beside Z in a general register, keeping XYZ. */
static inline v4sf point(v4sf v)
{
    v4si zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(1.0f), "r"(v));
    return (v4sf)__builtin_mips5900_pcpyld((v2di)__builtin_mips5900_prot3w(zw), (v2di)v);
}

static inline v4sf transform(const Matrix &m, v4sf v)
{
    u128 r0 = m.r[0], r1 = m.r[1], r2 = m.r[2], r3 = m.r[3];
    v4sf t, o;
    t = __builtin_mips5900_vmulbc(15, (v4sf)r0, v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (v4sf)r1, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (v4sf)r2, v, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, (v4sf)r3, v, 8, o);
    return o;
}

/* Returns 1 when the emitter is off screen or too small to draw. Otherwise stores its share of the screen and how
   far that share fades it. */
extern "C" s32 func_00164664(Emitter *self)
{
    if (self->mode == 1) {
        self->size = self->fade = 1.0f;
        return 0;
    }
    Settings *settings = self->settings;
    v4sf offset = vec4(0.0f, settings->height, 0.0f, 0.0f);
    offset = __builtin_mips5900_vmul(15, offset, self->scale, offset);
    v4sf world = transform(self->matrix, point(offset));

    f32 radius = settings->radius * self->maxScale;
    Matrix projection = D_0063D568->projection;
    u128 xRow = projection.r[0], yRow = projection.r[1];
    f32 width = getX((v4sf)xRow) * radius;
    f32 height = getY((v4sf)yRow) * radius;

    Matrix viewProjection = D_0063D568->viewProjection;
    v4si clip = (v4si)transform(viewProjection, world);
    f32 w = getW((v4sf)clip);
    if (!self->unclipped) {
        if (getZ(clip) < -width)
            return 1;
        f32 x = getX((v4sf)clip);
        f32 left = -w - width, right = w + width;
        if (x < left || x > right)
            return 1;
        f32 y = getY((v4sf)clip);
        f32 bottom = -w - height, top = w + height;
        if (y < bottom || y > top)
            return 1;
    }

    f32 size = width * height / (w * w);
    if (size < 0.001f)
        return 1;
    f32 &fade = self->fade;
    f32 fadeSize = settings->fadeSize;
    fade = fadeSize > 0.0f && size < fadeSize ? size / fadeSize : 1.0f;
    self->size = size;
    return 0;
}

} // namespace EmitterVisibility
