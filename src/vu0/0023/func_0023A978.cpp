/* Draws a box: a matrix with twice the half size on its diagonal and the center as its translation. Names are
   inferred. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant (0, 0, 0, 1) row. */
register v4sf unit asm("vf0");

struct DbgDraw;
extern "C" void func_002478EC(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by func_002478EC on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { func_002478EC(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

struct Vec4;

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    const s32 index;

    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
    void operator=(f32) const;
    void set(f32) const;
};

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    u128 t;
    /* matching device: the lane is shifted down with the quadword funnel shift; the nops are the
       padding the game's lane helper carries before the shift amount is set. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Matrix {
    Vec4 r[4];
    Matrix() throw();
};

extern "C" {
u128 func_0044BD80(u128, s32, f32) throw();
void func_00247C1C(DbgDraw *, const Matrix &, u128, s32) throw();
}

/* The lane write expanded in place; func_0044BD80 is the out-of-line copy of the same helper. */
inline void Lane::set(f32 value) const
{
    u128 old = vector->q;
    v2di mask, word;
    s32 shift = 16 - index * 4;
    mask = (v2di)(u128)0xFFFFFFFF;
    /* matching device: mask the raw float bits as an integer word. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: rotate the word and its mask to the lane; the nops are the helper's own padding. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1" : "+r"(word), "+r"(mask) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (v2di)(u128)0);
    vector->q = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((v2di)old, mask), word);
}

inline void Lane::operator=(f32 value) const { vector->q = func_0044BD80(vector->q, index, value); }

static inline Matrix Translate(Vec4 t)
{
    Matrix m;
    v2di z = (v2di)(u128)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t.q, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    m.r[3].q = (u128)w;
    m.r[0].q = (u128)r0;
    m.r[1].q = (u128)r1;
    m.r[2].q = (u128)r2;
    return Matrix(m);
}

struct Box {
    Vec4 center, size;
};

extern "C" void func_0023A978(Box *box, u128 color)
{
    Vec4 *size = &box->size;
    DbgDraw &draw = GetD_0072C6E0();
    s32 last = 2;
    Matrix m = Translate(box->center);
    m.r[0][0].set((*size)[0] * 2.0f);
    m.r[1][1] = (*size)[1] * 2.0f;
    m.r[2][last] = (*size)[last] * 2.0f;
    func_00247C1C(&draw, m, color, 0);
}
