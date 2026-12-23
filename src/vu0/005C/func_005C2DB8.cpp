/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: vf0 is the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline s32 equal(u128 a, u128 b)
{
    Words eq = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s32 r;
    /* matching device: reduce the lane mask to one flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    return r;
}

struct Name {
    u128 lo, hi;
};

struct Matrix {
    u128 row[4];
    Matrix() throw();
};

struct Entry {
    s32 (**vt)(Entry *, u128, Matrix *);
};

struct Self {
    u8 pad0[0x3A0];
    Name owner, joint;
};

extern "C" {
Entry *entities_find_0020B150(const Name *) throw();
u128 func_0035A17C(const Name *) throw();
void func_00441F40(Matrix *) throw();
u128 func_0044BD3C(f32, f32, f32, f32) throw();
Matrix func_005C2DB8(Self *self);
}

inline Matrix::Matrix() throw() { func_00441F40(this); }

static inline Matrix identity()
{
    Matrix m;
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.row[3] = w;
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    return Matrix(m);
}

static inline Matrix scaling(f32 s)
{
    Matrix m;
    Vec d = (Vec)func_0044BD3C(s, s, s, s);
    m.row[0] = (u128)__builtin_mips5900_vsub(14, d, d, d);
    m.row[1] = (u128)__builtin_mips5900_vsub(13, d, d, d);
    m.row[2] = (u128)__builtin_mips5900_vsub(11, d, d, d);
    m.row[3] = (u128)unit;
    return Matrix(m);
}

static inline bool unnamed(Self *self)
{
    s32 first = equal(self->owner.lo, 0);
    bool r = false;
    if (first)
        r = equal(self->owner.hi, 0);
    return r;
}

Matrix func_005C2DB8(Self *self)
{
    const Name *key = &self->owner;
    if (!unnamed(self)) {
        Entry *entry = entities_find_0020B150(key);
        if (entry) {
            Matrix m;
            if ((u8)entry->vt[3](entry, func_0035A17C(&self->joint), &m))
                return m;
            return scaling(0.0f);
        }
    }
    return identity();
}
