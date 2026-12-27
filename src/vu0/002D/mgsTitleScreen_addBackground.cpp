#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector color products. */
typedef float Vec __attribute__((vector_size(16)));

namespace {
struct Matrix { s128 x, y, z, pos; };
struct Quad { s128 pt[4]; };
/* Inferred from the camera lookup and the texture and color submissions. */
struct Context { s32 pad; void *camera; };
/* matching device: the word view keeps the height load before the DMA writes. */
union Tag { struct { u64 dma, vif; }; s32 words[4]; };
/* The two rotations reuse the same 64-byte slots as the vertex attributes. */
union Buffer { Matrix m; Quad q; };
struct Frame {
    Matrix result, view, model;
    Quad positions[3];
    Matrix first, second;
    Buffer tint, uv;
    Matrix rotation, product;
};
}

extern "C" {
extern Context *D_0064943C;
extern s32 pictureHeight;
void Matrix_construct(Matrix *);
Vec *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void *I3dPreparedCamera_getWorldToView(void *);
Matrix *Matrix_invert(Matrix *, void *);
f32 fastSin(f32);
f32 fastCos(f32);
s128 simd_Vector_make(f32, f32, f32, f32);
s128 *mgsTitleScreen_addDrawSettings(s128 *, u64, u64, u64, u64, u64);
s128 *mgsTitleScreen_addSlicedSpriteSt(u8 *, s32, f32, f32, f32, f32, f32, f32, f32, f32);
s32 GsStateEntry_useTexture(void *, s32);
s128 *dmaPacket_addTextureSettings(s128 *, s32);
s128 *dmaPacket_addColoredTriangleStrip(s128 *, Matrix *, s32, s128 *, s128 *, s128 *, s32);
}

static inline f32 low(s128 v)
{
    /* matching device: extract the low lane as float bits. */
    f32 f;
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline s128 opaque(s128 color)
{
    /* matching device: replace only the W lane with one. */
    s128 hi = m2c_ee_ppacw_bits(1.0f, color);
    return m2c_ee_pcpyld(m2c_ee_prot3w(hi), color);
}

static inline Vec scale(Vec v, f32 factor)
{
    return __builtin_mips5900_vmulf(15, v, factor, v);
}

/* matching device: inline the low-word packs for the twelve constant corners. */
static inline __attribute__((always_inline)) s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline void rotateX(Matrix &temp, Matrix &out, f32 angle)
{
    Matrix_construct(&temp);
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = pack(1.0f, 0.0f, 0.0f, 0.0f);
    s128 y = simd_Vector_make(0.0f, c, s, 0.0f);
    s128 z = simd_Vector_make(0.0f, -s, c, 0.0f);
    s128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    temp.x = x;
    temp.y = y;
    temp.z = z;
    temp.pos = w;
    out = temp;
}

static inline void rotateY(Matrix &temp, Matrix &out, f32 angle)
{
    Matrix_construct(&temp);
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 x = pack(c, 0.0f, -s, 0.0f);
    s128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    s128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    temp.x = x;
    temp.y = y;
    temp.z = z;
    temp.pos = w;
    out = temp;
}

static inline void multiply(Matrix &out, Matrix &a, Matrix &b)
{
    Matrix_construct(&out);
    Matrix_multiply(&out, &a, &b);
}

/* matching device: each four-vertex array has an empty constructor loop. */
static inline void prepareQuad()
{
    for (s32 i = 3; i != -1; --i) {}
}

/* matching device: each packet word combines two 64-bit values in a fresh register. */
static inline s128 word(u64 lo, u64 hi)
{
    s128 q;
    asm volatile("pcpyld %0,%1,%2" : "=r"(q) : "r"(hi), "r"(lo));
    return q;
}

static inline s128 *state(s128 *packet, u64 reg, u64 value)
{
    packet[0] = word(0x10000002, 0x5000000211000000ULL);
    packet[1] = word(0x1000000000008001ULL, 0xE);
    packet[2] = word(value, reg);
    return packet + 3;
}

/* Appends the coloured background of the title to a packet: one plain area and three moving layers of pictures, tilted
 * by the stick. */
extern "C" s128 *mgsTitleScreen_addBackground(s128 *packet, void *handle, s32 full, s32 amount,
                                const Vec *colors, f32 pitch, f32 yaw, f32 u, f32 v)
{
    Frame frame;
    Matrix_construct(&frame.result);
    Matrix_construct(&frame.view);
    Matrix_construct(&frame.model);
    void *camera = D_0064943C->camera;

    /* matching device: signed literals avoid runtime negation of the half-extents. */
    frame.positions[0].pt[0] = pack(-44.8f, -39.199997f, 0.0f, 1.0f);
    frame.positions[0].pt[1] = pack(44.8f, -39.199997f, 0.0f, 1.0f);
    frame.positions[0].pt[2] = pack(-44.8f, 39.199997f, 0.0f, 1.0f);
    frame.positions[0].pt[3] = pack(44.8f, 39.199997f, 0.0f, 1.0f);

    frame.positions[1].pt[0] = pack(-36.399998f, -31.849997f, 0.0f, 1.0f);
    frame.positions[1].pt[1] = pack(36.399998f, -31.849997f, 0.0f, 1.0f);
    frame.positions[1].pt[2] = pack(-36.399998f, 31.849997f, 0.0f, 1.0f);
    frame.positions[1].pt[3] = pack(36.399998f, 31.849997f, 0.0f, 1.0f);

    frame.positions[2].pt[0] = pack(-29.399998f, -25.724997f, 0.0f, 1.0f);
    frame.positions[2].pt[1] = pack(29.399998f, -25.724997f, 0.0f, 1.0f);
    frame.positions[2].pt[2] = pack(-29.399998f, 25.724997f, 0.0f, 1.0f);
    frame.positions[2].pt[3] = pack(29.399998f, 25.724997f, 0.0f, 1.0f);
    Matrix_invert(&frame.view, I3dPreparedCamera_getWorldToView(camera));

    f32 factor = 1.0f;
    s128 base = (s128)colors[0];
    if (!full) {
        factor = amount * (1.0f / 128.0f);
        Vec scaled = scale((Vec)base, factor);
        base = (s128)scaled;
    }
    u32 red = (s32)(low(base) * 255.0f);
    u32 blue = (s32)(low(m2c_ee_pcpyud(base, 0)) * 255.0f);
    u32 green = (s32)(low(m2c_ee_prot3w(base)) * 255.0f);
    u32 rgb = red | (green << 8) | (blue << 16) | 0x80000000;

    f32 height = pictureHeight;
    Tag *tag = (Tag *)packet;
    tag->dma = 0x10000006;
    tag->vif = 0x5000000600000000ULL;
    ++packet;
    packet = mgsTitleScreen_addDrawSettings(packet, 0x46, 0x33001, 0x8000000044ULL, 0, 0);
    tag = (Tag *)packet;
    tag->dma = 0x10000025;
    tag->vif = 0x5000002500000000ULL;
    ++packet;
    packet = mgsTitleScreen_addSlicedSpriteSt((u8 *)packet, rgb, -256.0f, -height * 0.5f, 0, 0,
                           256.0f, height * 0.5f, 1.0f, 1.0f);
    packet = state(packet, 0x42, 0x8000000044ULL);
    packet = state(packet, 0x47, 0x33001);

    rotateX(frame.tint.m, frame.second, pitch);
    rotateY(frame.uv.m, frame.tint.m, -yaw);
    multiply(frame.first, frame.second, frame.tint.m);
    frame.model = frame.first;
    frame.model.pos = pack(0, 0, 30.0f, 1.0f);

    const Vec *layer = colors + 1;
    for (s32 i = 0; i < 3; ++i) {
        prepareQuad();
        prepareQuad();
        rotateX(frame.rotation, frame.first, pitch);
        rotateY(frame.product, frame.rotation, -yaw);
        multiply(frame.second, frame.first, frame.rotation);
        frame.model = frame.second;
        frame.model.pos = pack(0, 0, 40.0f - i * 10.0f, 1.0f);
        multiply(frame.product, frame.view, frame.model);
        frame.result = frame.product;

        f32 size = (i + 2) * 2.0f;
        frame.uv.q.pt[0] = pack(u, v, 1.0f, 0);
        frame.uv.q.pt[1] = pack(u + size, v, 1.0f, 0);
        frame.uv.q.pt[2] = pack(u, v + size, 1.0f, 0);
        frame.uv.q.pt[3] = pack(u + size, v + size, 1.0f, 0);
        pitch *= 1.2f;
        yaw *= 1.2f;

        for (s32 j = 0; j < 4; ++j) {
            Vec scaled = scale(*layer, factor);
            frame.tint.q.pt[j] = opaque((s128)scaled);
        }
        ++layer;
        packet = dmaPacket_addTextureSettings(packet, GsStateEntry_useTexture(handle, i));
        packet = dmaPacket_addColoredTriangleStrip(packet, &frame.result, 4, frame.uv.q.pt, frame.tint.q.pt,
                               frame.positions[i].pt, 0);
    }
    return packet;
}
