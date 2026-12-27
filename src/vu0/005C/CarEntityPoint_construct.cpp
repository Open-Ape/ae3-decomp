/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix rows read from vf0. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

/* Layouts and names are inferred from the field accesses. */
struct Matrix;
extern "C" void Matrix_construct(Matrix *);

struct Rows {
    s128 x, y, z, w;
};
struct Matrix : Rows {
    inline Matrix() __attribute__((always_inline));
};
inline Matrix::Matrix() { Matrix_construct(this); }
struct Placement {
    s128 position, rotation;
};
struct Shot;
struct Link {
    Shot *owner;
    s32 unk4;
    f32 weight;
    Link() : owner(0), unk4(0), weight(1.0f) {}
};
struct Shot {
    Placement start;
    Link links[2];
    u8 pad38[8];
    s128 current, previous;
    Vec unk60, unk70;
    u8 pad80[0x10];
    f32 lastAngle, angle;
    u8 pad98[8];
    Matrix matrix;
    s32 unkE0;
    u8 unkE4;
    s32 unkE8;
    inline Shot(const Placement &) __attribute__((always_inline));
};

static inline f32 whole(f32 x)
{
    f32 count, result;
    /* matching device: truncate in the FPU, which C cannot express without a move to a general register. */
    asm("cvt.w.s %0,%1" : "=f"(count) : "f"(x));
    asm("cvt.s.w %0,%1" : "=f"(result) : "f"(count));
    return result;
}
static inline f32 reduce(f32 value, f32 period)
{
    return value - whole(value / period) * period;
}
/* Wraps an angle to [-pi, pi]. */
static inline f32 wrap(f32 angle)
{
    if (angle < 0.0f)
        return reduce(angle - 3.1415927f, 6.2831855f) + 3.1415927f;
    return reduce(angle + 3.1415927f, 6.2831855f) - 3.1415927f;
}
static inline void wrapInPlace(f32 &angle)
{
    f32 value = angle;
    angle = wrap(value);
}

/* The identity matrix, built from vf0. The scratch matrix is only constructed. */
static inline Rows identity() __attribute__((always_inline));
static inline Rows identity()
{
    Matrix scratch;
    Rows rows;
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    rows.w = w;
    rows.y = y;
    rows.x = x;
    rows.z = z;
    return rows;
}

inline Shot::Shot(const Placement &placement) : start(placement)
{
    unkE0 = 0;
    unkE4 = 0;
    current = start.position;
    links[0].owner = links[1].owner = this;
    previous = start.position;
    unk60 = unk70 = unit;
    wrapInPlace(angle = 1.5707964f);
    lastAngle = angle;
    Rows rows = identity();
    (Rows &)matrix = rows;
    unkE8 = 0;
}

inline void *operator new(unsigned, void *p) { return p; }

/* Sets up one of the four corner points of the monkey car at a start place, with an angle of 90 degrees and links
 * without target. */
extern "C" void CarEntityPoint_construct(Shot *self, const Placement &placement)
{
    new (self) Shot(placement);
}
