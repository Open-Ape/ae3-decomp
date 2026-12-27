#include "common.h"

/* Flags: -mvu0-use-vf1-vf31 (the folder's flags). */
/* Key fields inferred from the hash and equality checks in RenderContext_getState. */
struct Key {
    f32 sort;
    s32 *data;
    u32 count;
    u32 params[3];
};

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));
/* matching device: -mvu0-use-vf1-vf31 makes the unit vector available in vf0. */
register Vec unit asm("vf0");

struct Matrix {
    u128 x, y, z, w;
};
extern "C" void Matrix_construct(Matrix *);

static inline Matrix Identity()
{
    Matrix m;
    Matrix_construct(&m);
    v2di zero = (v2di)(s128)0;
    v2di w = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    v2di y = __builtin_mips5900_pcpyud(w, zero);
    v4si x = __builtin_mips5900_prot3w((v4si)y);
    v4si z = __builtin_mips5900_prot3w(x);
    m.w = (u128)w;
    m.x = (u128)x;
    m.y = (u128)y;
    m.z = (u128)z;
    return Matrix(m);
}

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v2di xy, zw;
    /* matching device: each inner pack takes the low words of two scalar inputs. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    /* matching device: pack X and Y in the same order as Z and W. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct ElemRef;
struct Vec4 {
    u128 q;
    Vec4() {}
    u128 get() const { return q; }
    void put(u128 v) { q = v; }
    ElemRef operator[](s32 i);
};
extern "C" {
void GsState_construct(Key *);
void *RenderContext_getState(void *, Key *);
s32 RenderContext_useState(void *, void *);
u32 RenderContext_beginPacket(void *, f32);
/* matching device: the packet end is passed as a pointer here; the definition takes the address as an s32. */
void RenderContext_endPacket(void *, u64 *);
u64 *dmaPacket_addCameraCall(u64 *, void *);
u64 *dmaPacket_addGsRegister(u64 *, u64, u64);
/* matching device: typed pointers; the matched definition declares words. */
u64 *dmaPacket_addColoredTriangleStrip(u64 *, Matrix *, s32, s32, Vec4 *, Vec4 *, u8 *);
u128 simd_Vector_with(u128, s32, f32);
extern void **renderContexts;
extern f32 D_0072F1C4;
}


static inline f32 lowWord(u128 v)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline u128 shiftDown(u128 v, s32 bytes)
{
    u128 t;
    /* matching device: preserve the shift latency before extracting the selected lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(bytes), "r"(v));
    return t;
}
static inline f32 getLane(u128 v, s32 i) { return lowWord(shiftDown(v, i * 4)); }
static inline u128 setLane(u128 v, s32 i, f32 f) { return simd_Vector_with(v, i, f); }
/* The lane write expanded in place; simd_Vector_with is the out-of-line copy of the same helper. */
static inline u128 setLaneInline(u128 old, s32 i, f32 value)
{
    v2di mask, word;
    s32 shift;
    mask = (v2di)(u128)0xFFFFFFFF;
    shift = 16 - i * 4;
    /* matching device: the value and the word share a register. */
    asm("pand %0,%1,%2" : "=r"(word) : "0"(value), "r"(mask));
    /* matching device: rotate the word and the mask with one shift amount; the second statement reads
       the word only to keep the order. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,%0,%0" : "+r"(word) : "r"(shift));
    asm("qfsrv %0,%0,%0" : "+r"(mask), "+r"(word) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
    mask = __builtin_mips5900_pand((v2di)old, mask);
    mask = __builtin_mips5900_por(mask, word);
    return (u128)mask;
}

/* A reference to one float lane of a vector.
   matching device: the small accessors keep the number of expanded instructions above 1000, where the
   compiler forgets its shared constants once; the register choice of the original depends on that. */
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    s32 index() const { return i; }
    Vec4 *target() const { return p; }
    u128 load() const { return target()->get(); }
    f32 value() const { return getLane(load(), index()); }
    operator f32() const { return value(); }
    void assign(f32 v) const { p->put(setLane(load(), index(), v)); }
    void operator=(f32 v) const { assign(v); }
    void set(f32 v) const { p->put(setLaneInline(load(), index(), v)); }
};
static inline ElemRef element(Vec4 *v, s32 i) { return ElemRef(v, i); }
inline ElemRef Vec4::operator[](s32 i) { return element(this, i); }

/* Draws the segment from a to b as two flat strips (eight points) in a color whose level fades with time. */
extern "C" void ButtonHelp_drawFloorLine(void *self, u128 a, u128 b)
{
    Key key;
    GsState_construct(&key);
    void *ctx = renderContexts[10];
    key.data = 0;
    key.count = 0;
    key.sort = 2100.0f;
    RenderContext_useState(ctx, RenderContext_getState(ctx, &key));
    u64 *p = (u64 *)RenderContext_beginPacket(ctx, 0.0f);
    p = dmaPacket_addCameraCall(p, ctx);
    p = dmaPacket_addGsRegister(p, 0x42, 0x8000000044ULL);
    p = dmaPacket_addGsRegister(p, 0x47, 0x51001);
    Matrix m = Identity();
    Vec4 *vertices = new Vec4[8];
    Vec4 *colors = new Vec4[8];
    u8 flags[8];

    vertices[0].q = a;
    vertices[0][0].set(vertices[0][0] + 0.3f);
    vertices[0][1] = 0.2f;
    vertices[0][3] = 1.0f;
    vertices[1].q = a;
    vertices[1][0] = vertices[1][0] - 0.3f;
    vertices[1][1] = 0.2f;
    vertices[1][3] = 1.0f;
    /* matching device: one more instruction in the live range of the third point's address. */
    asm("" : "+m"(vertices[1].q));
    vertices[2].q = b;
    vertices[2][0] = vertices[2][0] + 0.3f;
    vertices[2][1] = 0.2f;
    vertices[2][3] = 1.0f;
    vertices[3].q = b;
    vertices[3][0] = vertices[3][0] - 0.3f;
    vertices[3][1] = 0.2f;
    vertices[3][3] = 1.0f;
    vertices[4].q = a;
    vertices[4][2] = vertices[4][2] + 0.3f;
    vertices[4][1] = 0.2f;
    vertices[4][3] = 1.0f;
    vertices[5].q = a;
    vertices[5][2] = vertices[5][2] - 0.3f;
    vertices[5][1] = 0.2f;
    vertices[5][3] = 1.0f;
    vertices[6].q = b;
    vertices[6][2] = vertices[6][2] + 0.3f;
    vertices[6][1] = 0.2f;
    vertices[6][3] = 1.0f;
    vertices[7].q = b;
    vertices[7][2] = vertices[7][2] - 0.3f;
    vertices[7][1] = 0.2f;
    vertices[7][3] = 1.0f;

    f32 level = D_0072F1C4 * 0.6f;
    u128 color = MakeVec4(level, level, 1.0f, 0.6f);
    colors[0].q = color;
    colors[1].q = color;
    colors[2].q = color;
    colors[3].q = color;
    colors[4].q = color;
    colors[5].q = color;
    colors[6].q = color;
    colors[7].q = color;
    if (D_0072F1C4 <= 0)
        D_0072F1C4 = 1.0f;
    D_0072F1C4 -= 0.008f;
    flags[0] = 1;
    flags[1] = 1;
    flags[2] = 0;
    flags[3] = 0;
    flags[4] = 1;
    flags[5] = 1;
    flags[6] = 0;
    flags[7] = 0;
    p = dmaPacket_addColoredTriangleStrip(p, &m, 8, 0, colors, vertices, flags);
    delete[] vertices;
    delete[] colors;
    RenderContext_endPacket(ctx, p);
}
