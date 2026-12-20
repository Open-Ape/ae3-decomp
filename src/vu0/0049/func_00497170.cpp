/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the instruction schedule. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: use the architectural VU0 constant. */
register v4sf vz asm("vf0");

/* matching device: reinterpret the four lanes without a register move. */
static inline u128 Q(v4sf a) { return (u128)a; }
/* matching device: preserve the integer vector bits. */
static inline u128 Q(v4si a) { return (u128)a; }
/* matching device: preserve both packed halves. */
static inline u128 Q(v2di a) { return (u128)a; }
/* matching device: restore the VU0 vector view without conversion. */
static inline v4sf F(u128 a) { return (v4sf)a; }

/* matching device: pack the four scalar bit patterns with ppacw. */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

extern "C" void func_00441F40(void *);
struct MatrixT {
    v4si x, y, z;
    v4sf w;
    /* matching device: keep the call to the known matrix constructor. */
    MatrixT() { func_00441F40(this); }
    MatrixT(const MatrixT &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

extern "C" {
u128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
v4sf *func_00441F70(Matrix *, const void *, const void *);
void func_00267F8C(void *, Matrix *);
}

/* matching device: inline the rotation to preserve the temporary matrix layout. */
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

/* matching device: materialize the product directly in the result. */
static inline Matrix operator*(const MatrixT &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

struct Obj {
    u8 pad0[0x124];
    void *h124[4];
    u8 pad134[0xC];
    v4sf pos140[4];
    f32 angle180[4];
};

/* matching device: keep the returned translation separate from the local matrix. */
static inline MatrixT Translate(v4sf t)
{
    MatrixT m;
    /* The xyz mask and then the w mask write all four lanes of w; it needs no initial value. */
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.y = (v4si)r1;
    /* matching device: keep the X row live until after the Y store. */
    asm("" : "+r"(r0) : );
    m.x = r0;
    m.z = r2;
    return MatrixT(m);
}

extern "C" void func_00497170(Obj *self)
{
  for (int i = 0; i < 4; i++)
  {
    Matrix m = Translate(self->pos140[i]) * RotZ(self->angle180[i]);
    func_00267F8C(self->h124[i], &m);
  }

}
