/* matching device: -mvu0-use-vf1-vf31 enables the vector math; -fforce-addr orders the name compares. */
#include "m2c_ee_packed.h"
#include "name_compare.h"
#include "game/entity/SaruCar2Entity.h"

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

struct Name {
    s128 lo, hi;
    Name() {}
    Name(const Name &n) : lo(n.lo), hi(n.hi) {}
    bool operator==(const Name &n) const { return sameFirst(lo, n.lo) && sameName(hi, n.hi); }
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

extern "C" {
extern const Name D_007198F0, D_00719910, D_00719930, D_00719950, D_00719970, D_00719990, D_007199B0;
void Matrix_construct(Matrix *);
s32 LocatorSet_getMatrix(void *, s32, Matrix *);
void EffectHandle_remove(Handle *);
Handle effects_playScaled(Name, Vec, Vec);
Effect *EffectHandle_playback(Handle *);
}
inline Matrix::Matrix() { Matrix_construct(this); }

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

/* Changes the lamp of a monkey car to the color with the given name; does nothing if it has that color already. */
extern "C" void SaruCar2Entity_setLampColor(SaruCar2Entity *self, const Name &value)
{
    Name color;
    color = value;
    if (color != *(Name *)&self->fB70) {
        *(Name *)&self->fB70 = color;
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
        LocatorSet_getMatrix(self->bones, self->lampMark, &m);
        EffectHandle_remove((Handle *)&self->fB5C);
        *(Handle *)&self->fB5C = effects_playScaled(effect, transform(m, unit), transform(m, unitY()));
        EffectHandle_playback((Handle *)&self->fB5C)->active = 1;
    }
}
