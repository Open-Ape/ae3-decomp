/* wipe_drawPicture: draws a textured screen quad as two GS triangles. The ST coordinates come from the four
   corner points (+-1.2, +-1, 0, 1) transformed by RotZ(wipe_rotation[0].z) * Scale(wipe_rotation[1].z) *
   Translate(wipe_offset + wipe_areaOffset) and offset by (0.5, 0.5, 0, 0). It sets up a GsState with the texture from
   TexDb_findText(getTexDb(), D_0071E220), writes GS registers 0x42 (ALPHA), 8 (CLAMP) and 0x47 (TEST), emits
   the two triangles (dmaPacket_addStTriangle) and kicks the packet (RenderContext_endPacket).
   MakeVec4 is the game's inline Vec4(x, y, z, w) (its out-of-line copy is simd_Vector_make): two ppacw pairs and a
   final ppacw. Its zw pair is kept as a u128 and converted for the final pack; RotZ's (0, 0) zw pair is reused for
   the (0.5, 0.5, 0, 0) offset. Vector lanes are read with the game's element helper (out-of-line copy
   simd_Vector_get: nop x3, mtsab, qfsrv, then the sll low-word read). */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline u128 Q(v2di a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct GsState {
    s32 w[6];
    void SetTex(const s32 &t) { w[1] = (s32)&t; w[2] = 1; }
    GsState();
};

struct Ctx;
struct Holder { u8 pad[0x3C]; Ctx *ctx; };

extern "C" {
extern Holder *renderContexts;
extern s32 pictureHeight;
extern Vec4 wipe_offset;
extern Vec4 wipe_rotation[2];
extern Vec4 wipe_areaOffset;
extern u8 D_0071E220[];
s128 simd_Vector_make(f32, f32, f32, f32);
v4sf *Matrix_multiply(Matrix *dst, const Matrix *a, const Matrix *b);
f32 fastSin(f32);
f32 fastCos(f32);
s32 getTexDb(void);
s32 TexDb_findText(s32, void *);
s32 RenderContext_getState(Ctx *ctx, const GsState *st);
s32 RenderContext_useState(Ctx *ctx, s32 v);
u32 RenderContext_beginPacket(Ctx *ctx, f32 f);
s32 GsStateEntry_useTexture(s32 h, s32 i);
u8 *dmaPacket_addTextureSettings(u8 *pkt, s32 v);
u8 *dmaPacket_addGsRegister(u8 *pkt, u64 reg, u64 val);
u64 gs_packSt(f32 s, f32 t);
u64 gs_packXyz(s32 x, s32 y, s32 z);
u64 gs_packRgbaq(s32 r, s32 g, s32 b, s32 a, f32 q);
u8 *dmaPacket_addStTriangle(u8 *pkt, u64 xyz0, u64 xyz1, u64 xyz2, u64 st0, u64 st1, u64 st2, u64 rgbaq);
void RenderContext_endPacket(Ctx *ctx, u8 *pkt);
void wipe_drawPicture(void);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline Vec4 operator*(const Matrix &m, const Vec4 &p)
{
    v4sf t, o;
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), F(p.q), 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), F(p.q), 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), F(p.q), 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), F(p.q), 8, o);
    return Vec4(Q(o));
}

static inline v4sf Get(const Vec4 *const &p) { return F(p->q); }

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vadd(15, F(a.q), Get(&b), o);
    return Vec4(Q(o));
}

static inline Matrix RotZ(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, s, 0.0f, 0.0f), r1 = simd_Vector_make(-s, c, 0.0f, 0.0f),
         r2 = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix Scale(f32 s)
{
    Matrix m;
    v4sf v = F(simd_Vector_make(s, s, s, 0.0f));
    m.r[0].q = Q(__builtin_mips5900_vsub(14, v, v, v));
    m.r[1].q = Q(__builtin_mips5900_vsub(13, v, v, v));
    m.r[2].q = Q(__builtin_mips5900_vsub(11, v, v, v));
    m.r[3].q = Q(vz);
    return Matrix(m);
}

static inline Matrix Translate(Vec4 t)
{
    Matrix m;
    v4sf w;
    w = __builtin_mips5900_vmove(7, F(t.q), w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.r[3].q = Q(w);
    m.r[0].q = Q(r0);
    m.r[1].q = Q(r1);
    m.r[2].q = Q(r2);
    return Matrix(m);
}

static inline u64 ST(Vec4 &v)
{
    return gs_packSt(v[0], v[1]);
}

static inline u64 XYZ(s32 x, s32 y)
{
    return gs_packXyz(x, y << 4, 0);
}

void wipe_drawPicture(void)
{
    Vec4 q[4];
    Matrix world;
    world = RotZ(wipe_rotation[0][2]) * Scale(wipe_rotation[1][2]) * Translate(wipe_offset + wipe_areaOffset);
    Vec4 off = MakeVec4(0.5f, 0.5f, 0.0f, 0.0f);
    q[0] = world * Vec4(MakeVec4(-1.2f, -1.0f, 0.0f, 1.0f)) + off;
    q[1] = world * Vec4(MakeVec4(1.2f, -1.0f, 0.0f, 1.0f)) + off;
    q[2] = world * Vec4(MakeVec4(-1.2f, 1.0f, 0.0f, 1.0f)) + off;
    q[3] = world * Vec4(MakeVec4(1.2f, 1.0f, 0.0f, 1.0f)) + off;

    Ctx *ctx = renderContexts->ctx;
    GsState st;
    s32 tex = TexDb_findText(getTexDb(), D_0071E220);
    st.SetTex(tex);
    s32 h = RenderContext_getState(ctx, &st);
    RenderContext_useState(ctx, h);
    u8 *pkt = (u8 *)RenderContext_beginPacket(ctx, 0.0f);
    pkt = dmaPacket_addTextureSettings(pkt, GsStateEntry_useTexture(h, 0));
    pkt = dmaPacket_addGsRegister(pkt, 0x42, (1ULL << 39) | 0x44);
    pkt = dmaPacket_addGsRegister(pkt, 8, 5);
    pkt = dmaPacket_addGsRegister(pkt, 0x47, 0x31001);
    pkt = dmaPacket_addStTriangle(pkt, XYZ(0x7000, 0x800 - pictureHeight / 2), XYZ(0x9000, 0x800 - pictureHeight / 2),
                        XYZ(0x7000, pictureHeight / 2 + 0x800), ST(q[0]), ST(q[1]), ST(q[2]),
                        gs_packRgbaq(0x80, 0x80, 0x80, 0x80, 1.0f));
    pkt = dmaPacket_addStTriangle(pkt, XYZ(0x7000, pictureHeight / 2 + 0x800), XYZ(0x9000, pictureHeight / 2 + 0x800),
                        XYZ(0x9000, 0x800 - pictureHeight / 2), ST(q[2]), ST(q[3]), ST(q[1]),
                        gs_packRgbaq(0x80, 0x80, 0x80, 0x80, 1.0f));
    RenderContext_endPacket(ctx, pkt);
}
