/* func_003900B8: draws a textured screen quad as two GS triangles. The ST coordinates come from the four
   corner points (+-1.2, +-1, 0, 1) transformed by RotZ(D_00699DA0[0].z) * Scale(D_00699DA0[1].z) *
   Translate(D_00699D90 + D_00699DC0) and offset by (0.5, 0.5, 0, 0). It sets up a GsState with the texture from
   func_0028A508(func_0028A31C(), D_0071E220), writes GS registers 0x42 (ALPHA), 8 (CLAMP) and 0x47 (TEST), emits
   the two triangles (func_003B0C50) and kicks the packet (func_003B7798).
   MakeVec4 is the game's inline Vec4(x, y, z, w) (its out-of-line copy is func_0044BD3C): two ppacw pairs and a
   final ppacw. Its zw pair is kept as a u128 and converted for the final pack; RotZ's (0, 0) zw pair is reused for
   the (0.5, 0.5, 0, 0) offset. Vector lanes are read with the game's element helper (out-of-line copy
   func_0044BD5C: nop x3, mtsab, qfsrv, then the sll low-word read). */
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
extern Holder *D_00649434;
extern s32 D_00649DC4;
extern Vec4 D_00699D90;
extern Vec4 D_00699DA0[2];
extern Vec4 D_00699DC0;
extern u8 D_0071E220[];
u128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
v4sf *func_00441F70(Matrix *dst, const Matrix *a, const Matrix *b);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s32 func_0028A31C(void);
s32 func_0028A508(s32, void *);
s32 func_003B7A00(Ctx *ctx, const GsState *st);
s32 func_003B76D0(Ctx *ctx, s32 v);
u32 func_003B7740(Ctx *ctx, f32 f);
s32 func_003AFB68(s32 h, s32 i);
u8 *func_003AFE00(u8 *pkt, s32 v);
u8 *func_003AFE58(u8 *pkt, s32 reg, u64 val);
u64 func_003B1208(f32 s, f32 t);
u64 func_003B1248(s32 x, s32 y, s32 z);
u64 func_003B11D0(s32 r, s32 g, s32 b, s32 a, f32 q);
u8 *func_003B0C50(u8 *pkt, u64 xyz0, u64 xyz1, u64 xyz2, u64 st0, u64 st1, u64 st2, u64 rgbaq);
s32 func_003B7798(Ctx *ctx, u8 *pkt);
void func_003900B8(void);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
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
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(c, s, 0.0f, 0.0f), r1 = func_0044BD3C(-s, c, 0.0f, 0.0f),
         r2 = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix Scale(f32 s)
{
    Matrix m;
    v4sf v = F(func_0044BD3C(s, s, s, 0.0f));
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
    return func_003B1208(v[0], v[1]);
}

static inline u64 XYZ(s32 x, s32 y)
{
    return func_003B1248(x, y << 4, 0);
}

void func_003900B8(void)
{
    Vec4 q[4];
    Matrix world;
    world = RotZ(D_00699DA0[0][2]) * Scale(D_00699DA0[1][2]) * Translate(D_00699D90 + D_00699DC0);
    Vec4 off = MakeVec4(0.5f, 0.5f, 0.0f, 0.0f);
    q[0] = world * Vec4(MakeVec4(-1.2f, -1.0f, 0.0f, 1.0f)) + off;
    q[1] = world * Vec4(MakeVec4(1.2f, -1.0f, 0.0f, 1.0f)) + off;
    q[2] = world * Vec4(MakeVec4(-1.2f, 1.0f, 0.0f, 1.0f)) + off;
    q[3] = world * Vec4(MakeVec4(1.2f, 1.0f, 0.0f, 1.0f)) + off;

    Ctx *ctx = D_00649434->ctx;
    GsState st;
    s32 tex = func_0028A508(func_0028A31C(), D_0071E220);
    st.SetTex(tex);
    s32 h = func_003B7A00(ctx, &st);
    func_003B76D0(ctx, h);
    u8 *pkt = (u8 *)func_003B7740(ctx, 0.0f);
    pkt = func_003AFE00(pkt, func_003AFB68(h, 0));
    pkt = func_003AFE58(pkt, 0x42, (1ULL << 39) | 0x44);
    pkt = func_003AFE58(pkt, 8, 5);
    pkt = func_003AFE58(pkt, 0x47, 0x31001);
    pkt = func_003B0C50(pkt, XYZ(0x7000, 0x800 - D_00649DC4 / 2), XYZ(0x9000, 0x800 - D_00649DC4 / 2),
                        XYZ(0x7000, D_00649DC4 / 2 + 0x800), ST(q[0]), ST(q[1]), ST(q[2]),
                        func_003B11D0(0x80, 0x80, 0x80, 0x80, 1.0f));
    pkt = func_003B0C50(pkt, XYZ(0x7000, D_00649DC4 / 2 + 0x800), XYZ(0x9000, D_00649DC4 / 2 + 0x800),
                        XYZ(0x9000, 0x800 - D_00649DC4 / 2), ST(q[2]), ST(q[3]), ST(q[1]),
                        func_003B11D0(0x80, 0x80, 0x80, 0x80, 1.0f));
    func_003B7798(ctx, pkt);
}
