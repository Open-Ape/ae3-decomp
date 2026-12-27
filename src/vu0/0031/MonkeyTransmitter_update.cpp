/* Builds the matrix of an effect that follows a character: it sits on a bone or above the ground, facing the
   character's direction or the opposite one. */
#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: the returned matrix is built in its place; an assignment would copy it there. */
inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }

/* matching device: -mvu0-use-vf1-vf31 makes the VU constant available. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Point { s128 v; };
struct Name { s128 lo, hi; };
struct Matrix { Vec x, y, z, pos; };
struct Body {
    u8 pad0[0x40];
    s128 position;
    Point direction;
};

/* Inferred from this update. */
struct Follow {
    Matrix matrix;
    s32 timer;
    bool raised, behind;
};

extern "C" {
extern const Name D_007077C0, D_007077E0;
s32 Puppet_isOnScreen(Body *, s32);
Matrix Puppet_markMatrixByName(Body *, const Name *);
s128 MonkeyTransmitter_raisePoint(s128);
void boss_Matrix_construct(Matrix *, s128, s128, s128, s128);
s32 secondsToFrames(f32);
}

static inline f32 getX(s128 v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}
static inline f32 getY(s128 v) { return getX(m2c_ee_prot3w(v)); }
static inline s128 raw(Vec v) { return (s128)v; }

static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }
static inline Vec negate(Vec v)
{
    Vec zero;
    zero = __builtin_mips5900_vsub(15, unit, unit, zero);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}
static inline Vec cross(Vec a, Vec b)
{
    b = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    return b;
}
static inline Vec UnitY()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    v = __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
    return v;
}

/* matching device: returning the last write directly gives this vector the next VU register. */
static inline Vec UnitYDirect()
{
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

extern "C" void MonkeyTransmitter_update(Follow *self, Body *body)
{
    Matrix m;
    Name bone;
    if (!Puppet_isOnScreen(body, 1)) {
        self->raised = false;
        self->timer = 0;
    } else if (self->timer <= 0) {
        bone = D_007077C0;
        new (&m) Matrix(Puppet_markMatrixByName(body, &bone));
        self->raised = getY((s128)m.pos) < getY(body->position) - 3.0f;
        self->timer = secondsToFrames(0.6f);
    }
    Point heading = body->direction;
    Point facing = heading;
    Vec point;
    if (self->raised) {
        bone = D_007077E0;
        new (&m) Matrix(Puppet_markMatrixByName(body, &bone));
        point = add(m.pos, UnitY());
    } else {
        point = (Vec)MonkeyTransmitter_raisePoint(body->position);
    }
    if (self->behind) {
        Vec back = sub(point, scale((Vec)facing.v, 7.0f));
        point = sub(back, scale(UnitY(), 4.0f));
        heading.v = raw(negate((Vec)facing.v));
    }
    Vec axis = UnitY();
    Vec up = UnitYDirect();
    Vec side = cross(axis, (Vec)heading.v);
    boss_Matrix_construct(&m, raw(side), raw(up), heading.v, raw(point));
    self->matrix = m;
}
