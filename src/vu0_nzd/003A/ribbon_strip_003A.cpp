#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the unit row and the reciprocal square root. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Point;

/* A reference to one lane of a point. */
struct Lane {
    Point *const point;
    s32 index;
    Lane(Point *p, s32 i) : point(p), index(i) {}
    operator f32() const;
    void set(f32 value) const;
    void operator=(f32 value) const;
};
struct Point {
    s128 q;
    Point() {}
    Lane operator[](s32 i) { return Lane(this, i); }
};
struct Matrix { s128 x, y, z, w; };
struct Context;

/* Sort key, data list and its length, set up by the constructor. */
struct Key;
extern "C" void GsState_construct(Key *);
struct Key {
    f32 sort;
    s32 *data;
    u32 count;
    u32 params[3];
    Key() { GsState_construct(this); }
};

/* Layout inferred from the ring indexing: samples run backwards from head. */
struct Sample { s128 position, normal; };
struct Ribbon {
    s32 count, head;
    u8 pad8[4];
    Sample *samples;
    u8 pad10[8];
    s32 *valid;
};
static inline s32 &pick(s32 *p, s32 i) { return p[i]; }
static inline Sample &pick(Sample *p, s32 i) { return p[i]; }

extern "C" {
extern Context **renderContexts;
s32 screen_isPictureDropped(void);
void Matrix_construct(Matrix *);
void *RenderContext_getState(Context *, const Key *);
s32 RenderContext_useState(Context *, void *);
/* matching device: the packet is a pointer here; the definition returns an integer. */
u64 *RenderContext_beginPacket(Context *, f32);
/* matching device: the packet end is passed as a pointer here; the definition takes the address as an s32. */
void RenderContext_endPacket(Context *, u64 *);
u64 *dmaPacket_addCameraCall(u64 *, Context *);
u64 *dmaPacket_addGsRegister(u64 *, u64, u64);
/* matching device: the arguments have their real types here; the definition takes integers. */
u64 *dmaPacket_addColoredTriangleStrip(u64 *, const Matrix *, s32, s32, Point *, Point *, u8 *);
s128 simd_Vector_with(s128, s32, f32);
}

inline Lane::operator f32() const
{
    s128 q = point->q;
    s128 t;
    /* matching device: keep the shift latency before extracting a lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

static inline s128 setLane(s128 q, s32 index, f32 value)
{
    index *= 4;
    s32 shift = 16 - index;
    Pair mask;
    /* matching device: build a mask with only its low word set. */
    asm("por %0,$0,$0\n\tlui %0,0xffff\n\tdsrl32 %0,%0,0" : "=r"(mask));
    Pair word;
    /* matching device: isolate the low word of the scalar. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: keep the shift latency and rotate the word and the mask into the lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(word), "+r"(mask) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (Pair)(s128)0);
    return (s128)__builtin_mips5900_por(__builtin_mips5900_pand((Pair)q, mask), word);
}

/* The first lane update is expanded in place; the others call the shared copy. */
inline void Lane::operator=(f32 value) const { point->q = simd_Vector_with(point->q, index, value); }
inline void Lane::set(f32 value) const { point->q = setLane(point->q, index, value); }

/* matching device: always_inline and const parameters load each constant where it is packed. */
static inline s128 vec4(const f32 x, const f32 y, const f32 z, const f32 w) __attribute__((always_inline));
static inline s128 vec4(const f32 x, const f32 y, const f32 z, const f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }
static inline Vec cross(Vec a, Vec b) { return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a); }
static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inverse, v);
    return d;
}

/* Replaces the fourth component. */
static inline s128 withW(s128 v, const f32 w)
{
    s128 t = m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v));
    return m2c_ee_pcpyld(t, v);
}
static inline f32 getW(s128 v)
{
    s128 high = m2c_ee_prot3w(m2c_ee_pcpyud(v, 0));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(high));
    return f;
}

static inline Matrix identity()
{
    Matrix m;
    Matrix_construct(&m);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.y = y;
    m.x = x;
    m.w = w;
    m.z = z;
    return Matrix(m);
}

/* Draws the ribbon behind a moving object, facing across its recorded normals. */
extern "C" void Ribbon_drawOnGround(Ribbon *ribbon, Point color, f32 width)
{
    if (screen_isPictureDropped())
        return;
    Key key;
    Context *context = renderContexts[10];
    key.data = 0;
    key.count = 0;
    key.sort = 2100.0f;
    RenderContext_useState(context, RenderContext_getState(context, &key));
    u64 *p = RenderContext_beginPacket(context, 0.0f);
    p = dmaPacket_addCameraCall(p, context);
    p = dmaPacket_addGsRegister(p, 0x42, 0x8000000044ULL);
    p = dmaPacket_addGsRegister(p, 0x47, 0x51001);
    Matrix world = identity();
    Point *points = new Point[ribbon->count * 2];
    Point *colors = new Point[ribbon->count * 2];
    u8 breaks[ribbon->count * 2];
    f32 limit = color[3];
    f32 alpha = 0.0f;
    bool active = false;
    for (s32 i = 0; i < ribbon->count; i++) {
        s32 index = (ribbon->head + ribbon->count - i - 1) % ribbon->count;
        s32 previous = (index + ribbon->count - 1) % ribbon->count;
        if (!pick(ribbon->valid, index) || !pick(ribbon->valid, previous)) {
            breaks[i * 2 + 1] = breaks[i * 2] = true;
            points[i * 2].q = (s128)(Words)add((Vec)pick(ribbon->samples, index).position, (Vec)vec4(width, 1.0f, 0.0f, 0.0f));
            points[i * 2 + 1].q = (s128)(Words)add((Vec)pick(ribbon->samples, index).position, (Vec)vec4(-width, 1.0f, 0.0f, 0.0f));
            points[i * 2][3].set(1.0f);
            points[i * 2 + 1][3] = 1.0f;
            active = false;
        } else {
            if (active) {
                breaks[i * 2] = false;
                breaks[i * 2 + 1] = false;
                alpha += 0.05f;
                if (alpha > limit)
                    alpha = limit;
            } else {
                breaks[i * 2 + 1] = breaks[i * 2] = true;
                active = true;
            }
            Vec position = (Vec)pick(ribbon->samples, index).position;
            Vec side = normalized(cross((Vec)pick(ribbon->samples, index).normal, sub((Vec)pick(ribbon->samples, previous).position, position)));
            points[i * 2].q = withW((s128)(Words)add(add((Vec)vec4(0.0f, 0.3f, 0.0f, 0.0f), position), scale(side, width)), 1.0f);
            points[i * 2 + 1].q = withW((s128)(Words)sub(add((Vec)vec4(0.0f, 0.3f, 0.0f, 0.0f), position), scale(side, width)), 1.0f);
        }
        colors[i * 2].q = withW(color.q, alpha);
        colors[i * 2 + 1].q = withW(color.q, alpha);
    }
    alpha = 1.0f;
    for (s32 i = 0; i < ribbon->count; i++) {
        s32 j = ribbon->count - 1 - i;
        if (breaks[j * 2])
            alpha = 1.0f;
        else
            alpha = (alpha - 0.05f) >? 0.0f;
        if (alpha > 0.0f) {
            s128 c = colors[j * 2].q;
            colors[j * 2 + 1].q = colors[j * 2].q = withW(c, (getW(c) - alpha) >? 0.0f);
        }
    }
    p = dmaPacket_addColoredTriangleStrip(p, &world, ribbon->count * 2, 0, colors, points, (u8 *)breaks);
    delete[] points;
    delete[] colors;
    RenderContext_endPacket(context, p);
}

/* Draws the wall behind a moving object, narrowing by a tenth per sample. */
extern "C" void Ribbon_drawNarrowing(Ribbon *ribbon, Point color, f32 width)
{
    Key key;
    Context *context = renderContexts[10];
    key.data = 0;
    key.count = 0;
    key.sort = 3000.0f;
    RenderContext_useState(context, RenderContext_getState(context, &key));
    u64 *p = RenderContext_beginPacket(context, 0.0f);
    p = dmaPacket_addCameraCall(p, context);
    p = dmaPacket_addGsRegister(p, 0x42, 0x8000000048ULL);
    Matrix world = identity();
    Point *points = new Point[ribbon->count * 2];
    Point *colors = new Point[ribbon->count * 2];
    u8 breaks[ribbon->count * 2];
    bool active = false;
    f32 alpha = color[3];
    for (s32 i = 0; i < ribbon->count; i++) {
        s32 index = (ribbon->head + ribbon->count - i - 1) % ribbon->count;
        s32 previous = (index + ribbon->count - 1) % ribbon->count;
        if (!pick(ribbon->valid, index) || !pick(ribbon->valid, previous)) {
            breaks[i * 2 + 1] = breaks[i * 2] = true;
            active = false;
            points[i * 2].q = (s128)(Words)add((Vec)pick(ribbon->samples, index).position, (Vec)vec4(width, 1.0f, 0.0f, 0.0f));
            points[i * 2 + 1].q = (s128)(Words)add((Vec)pick(ribbon->samples, index).position, (Vec)vec4(-width, 1.0f, 0.0f, 0.0f));
            points[i * 2][3] = 1.0f;
            points[i * 2 + 1][3] = 1.0f;
        } else {
            if (active) {
                breaks[i * 2] = false;
                breaks[i * 2 + 1] = false;
            } else {
                breaks[i * 2 + 1] = breaks[i * 2] = true;
                active = true;
            }
            s128 position = pick(ribbon->samples, index).position;
            Vec side = normalized(cross((Vec)vec4(0.0f, 1.0f, 0.0f, 0.0f), sub((Vec)pick(ribbon->samples, previous).position, (Vec)position)));
            points[i * 2].q = (s128)(Words)add(add((Vec)vec4(0.0f, 0.3f, 0.0f, 0.0f), (Vec)position), scale(side, width));
            points[i * 2 + 1].q = (s128)(Words)sub(add((Vec)vec4(0.0f, 0.3f, 0.0f, 0.0f), (Vec)position), scale(side, width));
            points[i * 2][3] = 1.0f;
            points[i * 2 + 1][3] = 1.0f;
            if (width > 0.1f)
                width -= 0.1f;
        }
        colors[i * 2].q = withW(color.q, alpha);
        colors[i * 2 + 1].q = withW(color.q, alpha);
    }
    alpha = color[3];
    for (s32 i = 0; i < ribbon->count; i++) {
        s32 j = ribbon->count - 1 - i;
        if (breaks[j * 2])
            alpha = color[3];
        else
            alpha = (alpha - 0.1f) >? 0.0f;
        if (alpha > 0.0f) {
            s128 c = colors[j * 2].q;
            colors[j * 2 + 1].q = colors[j * 2].q = withW(c, (getW(c) - alpha) >? 0.0f);
        }
    }
    p = dmaPacket_addColoredTriangleStrip(p, &world, ribbon->count * 2, 0, colors, points, (u8 *)breaks);
    delete[] points;
    delete[] colors;
    RenderContext_endPacket(context, p);
}
