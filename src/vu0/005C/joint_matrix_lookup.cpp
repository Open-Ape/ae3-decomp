/* matching device: -mvu0-use-vf1-vf31 enables the VU0 moves in the translation matrix. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix {
    s128 x, y, z, w;
};

/* Layout inferred from the matrix copies and the model calls. Names are guesses. */
struct Actor {
    u8 pad[0x30];
    s128 position;
    u8 pad40[0x180];
    void *model;
    u8 pad1C4[0x8C];
    Matrix pending;
};

extern "C" {
extern const s128 D_007171B0, D_007171C0;
extern const Name D_007171D0;
void func_00441F40(Matrix *);
void *func_00268AA4(void *);
s32 func_00256444(void *, const Name &);
s32 func_00256490(void *, s32, Matrix *);
}

static inline void identity(Matrix &copy, Matrix &m)
{
    func_00441F40(&m);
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
    func_00441F40(&m);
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
    return func_00256444(parts, name);
}

extern "C" s32 func_005CC05C(Actor *self, s128 key, Matrix *out)
{
    if (m2c_ee_eq128(key, D_007171B0)) {
        *out = self->pending;
        Matrix copy, m;
        identity(copy, m);
        self->pending = copy;
        return true;
    }
    if (m2c_ee_eq128(key, D_007171C0)) {
        void *parts;
        s32 index;
        if (!self->model || !(parts = func_00268AA4(self->model)) || (index = find(parts, D_007171D0)) < 0) {
            Matrix copy, m;
            translate(copy, m, self->position);
            *out = copy;
            return true;
        }
        Matrix joint;
        func_00441F40(&joint);
        func_00256490(parts, index, &joint);
        *out = joint;
        return true;
    }
    return false;
}
