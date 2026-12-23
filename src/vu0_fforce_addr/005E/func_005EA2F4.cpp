/* matching device: -mvu0-use-vf1-vf31 enables the vector math; -fforce-addr orders the name compares. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

/* matching device: the dead store to lo delays the if-conversion until after the combine pass, which keeps the
 * sltiu separate from the branch. */
static inline s64 sameFirst(s128 a, s128 b)
{
    s128 mask = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    u64 lo = mask;
    u64 n;
    /* matching device: invert the packed equality mask. */
    __asm__("nor %0,$0,%1" : "=r"(n) : "r"(lo));
    s64 r = 0;
    if (n == 0) {
        r = 1;
        lo = 0;
    }
    return r;
}
static inline s32 same(s128 a, s128 b)
{
    s128 mask = m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: reduce the packed equality mask to a boolean. */
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"((u64)mask));
    return result;
}

struct Name {
    s128 lo, hi;
    Name() {}
    Name(const Name &n) : lo(n.lo), hi(n.hi) {}
    bool operator==(const Name &n) const { return sameFirst(lo, n.lo) && same(hi, n.hi); }
    bool operator!=(const Name &n) const { return !(*this == n); }
};
/* matching device: the nontrivial copy passes the result through a hidden pointer. */
struct Handle {
    s16 id, generation;
    Handle(const Handle &h) : id(h.id), generation(h.generation) {}
};
struct Effect { u8 pad; u8 active; };
struct Matrix {
    Vec row[4];
    Matrix();
};

/* Layout shared with SaruCar2Entity_update. Names inferred from the effect calls. */
struct Self {
    u8 pad[0xB54];
    void *model;
    s32 joint;
    Handle lamp;
    u8 padB60[0x10];
    Name color;
};

extern "C" {
extern const Name D_007198F0, D_00719910, D_00719930, D_00719950, D_00719970, D_00719990, D_007199B0;
void func_00441F40(Matrix *);
s32 func_00256490(void *, s32, Matrix *);
void func_00165220(Handle *);
Handle func_00165518(Name, Vec, Vec);
Effect *func_001652F0(Handle *);
}
inline Matrix::Matrix() { func_00441F40(this); }

static inline Vec transform(const Matrix &m, Vec v)
{
    Vec acc, out;
    acc = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, acc);
    acc = __builtin_mips5900_vmaddbc(15, acc, m.row[1], v, 2, acc);
    acc = __builtin_mips5900_vmaddbc(15, acc, m.row[2], v, 4, acc);
    out = __builtin_mips5900_vmaddbc(15, acc, m.row[3], v, 8, out);
    return out;
}

static inline Vec unitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return v;
}

extern "C" void func_005EA2F4(Self *self, const Name &value)
{
    Name color;
    color = value;
    if (color != self->color) {
        self->color = color;
        Name effect, red, blue, yellow;
        red = D_007198F0;
        if (color == red) {
            effect = D_00719910;
        } else {
            blue = D_00719930;
            if (color == blue) {
                effect = D_00719950;
            } else {
                yellow = D_00719970;
                if (color == yellow)
                    effect = D_00719990;
                else
                    effect = D_007199B0;
            }
        }
        Matrix m;
        func_00256490(self->model, self->joint, &m);
        func_00165220(&self->lamp);
        self->lamp = func_00165518(effect, transform(m, unit), transform(m, unitY()));
        func_001652F0(&self->lamp)->active = 1;
    }
}
