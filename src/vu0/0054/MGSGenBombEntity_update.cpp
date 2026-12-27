/* Counts down an effect and, each time it runs out, throws one piece in a random upward direction. */
#include "game/entity/MGSGenBombEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: VU0 constant register */
register Vec unit asm("vf0");

typedef simd::Octaword Name;
struct Matrix { s128 x, y, z, w; };

extern "C" {
extern f32 game_pictureTime;
extern u8 gameRandom[];
extern const char D_006FA1F8[], D_006FA208[];
s32 mgsStage_getAlertState() throw();
void Matrix_construct(Matrix *) throw();
f32 Random_float(void *, f32, f32) throw();
f32 fastSin(f32) throw();
f32 fastCos(f32) throw();
s128 simd_withW(Vec, f32) throw();
void Matrix_fromQuaternion(Matrix *, s128) throw();
Name Octaword_fromText(const char *) throw();
void MGSGrenadeEntity_create(const Name &, const char *, MGSGenBombEntity *, const Matrix &, Vec, f32) throw();
void MGSGenBombEntity_update(MGSGenBombEntity *self);
}
static inline Vec scale(Vec a, f32 f) { return __builtin_mips5900_vmulf(15, a, f, a); }

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    /* matching device: the result is written over the squared length, which keeps both in one register. */
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* matching device: ppacw takes the float bits, X and Y first. */
static inline Vec vector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return (Vec)m2c_ee_ppacw(zw, xy);
}

static inline s128 rotation(Vec axis, f32 angle)
{
    f32 half = angle * 0.5f;
    Vec v = scale(axis, fastSin(half));
    return simd_withW(v, fastCos(half));
}

static inline Vec transform(const Matrix &m, Vec v)
{
    Vec t = __builtin_mips5900_vmulbc(15, (Vec)m.x, v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.y, v, 2, v);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.z, v, 4, v);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)m.w, v, 8, v);
}

/* matching device: one variable holds each row in turn, from the last row back to the first. */
static inline void identity(Matrix &m)
{
    s128 zero = 0;
    s128 row = m2c_ee_pcpyud(zero, m2c_ee_prot3w((s128)unit));
    m.w = row;
    row = m2c_ee_pcpyud(row, zero);
    m.y = row;
    row = m2c_ee_prot3w(row);
    m.x = row;
    m.z = m2c_ee_prot3w(row);
}

void MGSGenBombEntity_update(MGSGenBombEntity *self)
{
    if (mgsStage_getAlertState() == 2) {
        self->timer -= game_pictureTime;
        if (self->timer < 0.0f) {
            Matrix m;
            self->timer = self->interval;
            Matrix_construct(&m);
            f32 angle = Random_float(gameRandom, 0.0f, 1.0f) * 0.01745329f;
            f32 speed = Random_float(gameRandom, self->minimumSpeed, self->maximumSpeed);
            Vec axis = normalized(vector(Random_float(gameRandom, -1.0f, 1.0f), Random_float(gameRandom, -1.0f, 1.0f),
                                         Random_float(gameRandom, -1.0f, 1.0f), 0.0f));
            Matrix_fromQuaternion(&m, rotation(axis, angle));
            Vec direction = transform(m, self->direction);
            identity(m);
            m.w = self->place;
            MGSGrenadeEntity_create(Octaword_fromText(D_006FA1F8), D_006FA208, self, m, scale(direction, speed), 2.0f);
        }
    }
}
