/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"
#include "name_compare.h"
#include "m2c_ee_packed.h"
#include "game/entity/BreakableEntity.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 is the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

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

extern "C" {
Entry *entities_findByName(const Name *) throw();
u128 quadword_fromText(const Name *) throw();
void Matrix_construct(Matrix *) throw();
u128 simd_Vector_make(f32, f32, f32, f32) throw();
Matrix BreakableEntity_getSnapMatrix(BreakableEntity *self);
}

inline Matrix::Matrix() throw() { Matrix_construct(this); }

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
    Vec d = (Vec)simd_Vector_make(s, s, s, s);
    m.row[0] = (u128)__builtin_mips5900_vsub(14, d, d, d);
    m.row[1] = (u128)__builtin_mips5900_vsub(13, d, d, d);
    m.row[2] = (u128)__builtin_mips5900_vsub(11, d, d, d);
    m.row[3] = (u128)unit;
    return Matrix(m);
}

static inline bool unnamed(BreakableEntity *self)
{
    s32 first = emptyName(*(u128 *)&self->settings.parent);
    bool r = false;
    if (first)
        r = emptyName((*(u128 *)((u8 *)&self->settings.parent + 16)));
    return r;
}

/* Matrix of the point of another object to which this one is fixed: the unit matrix without such an object, scale zero
 * if the point is missing. */
Matrix BreakableEntity_getSnapMatrix(BreakableEntity *self)
{
    const Name *key = (Name *)&self->settings.parent;
    if (!unnamed(self)) {
        Entry *entry = entities_findByName(key);
        if (entry) {
            Matrix m;
            if ((u8)entry->vt[3](entry, quadword_fromText((Name *)&self->settings.parentPoint), &m))
                return m;
            return scaling(0.0f);
        }
    }
    return identity();
}
