/* matching device: -mvu0-use-vf1-vf31 enables the VU0 moves in the translation matrix. */
#include "game/entity/CarEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

typedef simd::Octaword Name;
struct Matrix {
    s128 x, y, z, w;
};

extern "C" {
extern const s128 D_007171B0, D_007171C0;
extern const Name D_007171D0;
void Matrix_construct(Matrix *);
void *Model_getMarks(void *);
s32 LocatorSet_find(void *, const Name &);
s32 LocatorSet_getMatrix(void *, s32, Matrix *);
}

static inline void identity(Matrix &copy, Matrix &m)
{
    Matrix_construct(&m);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = w;
    m.x = x;
    m.y = y;
    m.z = z;
    copy = m;
}

static inline void translate(Matrix &copy, Matrix &m, s128 position)
{
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)position, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 row = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(row, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = (s128)w;
    m.x = x;
    m.y = y;
    m.z = z;
    copy = m;
}

static inline s32 find(void *parts, const Name &key)
{
    Name name = key;
    return LocatorSet_find(parts, name);
}

extern "C" s32 CarEntity_getMatrix(CarEntity *self, s128 key, Matrix *out)
{
    if (sameName(key, D_007171B0)) {
        *out = *(Matrix *)self->drag;
        Matrix copy, m;
        identity(copy, m);
        *(Matrix *)self->drag = copy;
        return true;
    }
    if (sameName(key, D_007171C0)) {
        void *parts;
        s32 index;
        if (!self->model || !(parts = Model_getMarks(self->model)) || (index = find(parts, D_007171D0)) < 0) {
            Matrix copy, m;
            translate(copy, m, self->position);
            *out = copy;
            return true;
        }
        Matrix joint;
        Matrix_construct(&joint);
        LocatorSet_getMatrix(parts, index, &joint);
        *out = joint;
        return true;
    }
    return false;
}
