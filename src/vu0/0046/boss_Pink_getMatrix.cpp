// Answers the placement query for the name word D_006BDAF0: a translation 10 above the object's position, or one at
// y = -10000 when the object's scale at 0x2A74 is not 1.0.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 (the constant 0, 0, 0, 1 row) read as a global register variable. */
register v4sf vz asm("vf0");

/* matching device: the two half packs are asm ppacw so they keep the retail order; the upper pair is a plain
   quadword, which keeps its own register. */
static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    s128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw((v4si)zw, xy);
}

/* matching device: the 128-bit compare tail (ppach, nor, sltiu) in asm, as in the 128-bit recipe. */
static inline s32 Equal(v4si a, v4si b)
{
    v4si bits = __builtin_mips5900_pceqw(a, b);
    s32 result;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(bits));
    return result;
}

/* matching device: the row types are those of the instructions that build them; they fix the order of the stores. */
struct Rows {
    v2di x, y;
    s128 z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct Matrix {
    s128 x, y, z, w;
    /* matching device: the source is taken by value and its rows are stored y, z, x, w. */
    void operator=(Rows m)
    {
        y = (s128)m.y;
        z = (s128)m.z;
        x = (s128)m.x;
        w = (s128)m.w;
    }
};

struct boss_Pink {
    u8 pad[0xF0];
    v4sf position;
    u8 pad100[0x2974];
    f32 scale;
};

extern "C" {
extern v4si D_006BDAF0;
void func_00441F40(Rows *);
s32 boss_Pink_getMatrix(boss_Pink *self, v4si name, Matrix *out);
}

static inline Rows Translate(v4sf t)
{
    Rows m;
    func_00441F40(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di zero = (v2di)(s128)0;
    v2di unit = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di y = __builtin_mips5900_pcpyud(unit, zero);
    v4si x = __builtin_mips5900_prot3w((v4si)y);
    v4si z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = (v2di)x;
    m.z = (s128)z;
    m.y = y;
    return Rows(m);
}

s32 boss_Pink_getMatrix(boss_Pink *self, v4si name, Matrix *out)
{
    if (Equal(name, D_006BDAF0)) {
        v4sf offset = (v4sf)MakeVec4(0.0f, 10.0f, 0.0f, 0.0f);
        *out = Translate(__builtin_mips5900_vadd(15, self->position, offset, self->position));
        if (self->scale != 1.0f)
            *out = Translate((v4sf)MakeVec4(0.0f, -10000.0f, 0.0f, 0.0f));
        return 1;
    }
    return 0;
}
