#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Vector;
/* One component of a vector, read by index. */
struct Component {
    Vector *vector;
    s32 index;
    Component(Vector *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
};
struct Vector {
    Vec v;
    Component operator[](s32 i) { return Component(this, i); }
};
inline Component::operator f32() const {
    s128 shifted;
    f32 value;
    /* matching device: shift the selected lane down; the nops belong to the shift amount set-up. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(vector->v));
    /* matching device: read the low word as a float. */
    __asm__("sll %0,%1,0" : "=r"(value) : "r"(shifted));
    return value;
}

struct Name { u128 a, b; };
struct Matrix { Vector right, up, forward, position; };
struct Body;

/* matching device: the returned matrix is built in its place; an assignment would copy it there. */
inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }
extern "C" {
extern const Name D_00706270, D_00706290, D_007062B0;
Matrix Puppet_markMatrixByName(Body *body, const Name *bone);
void Puppet_getNodeMatrixByName(Matrix *out, Body *body, const Name *bone);
void shadow_addUnderLine(Vec from, Vec to, s32 a, s32 b, f32 c, f32 d, f32 e);
}

static inline s128 setY(s128 point, f32 y) {
    s128 low;
    /* matching device: replace the second word while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(point));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(point, point), low);
}
static inline Vec add(Vec a, Vec b) {
    Vec r;
    r = __builtin_mips5900_vadd(15, a, b, r);
    return r;
}
static inline Vec sub(Vec a, Vec b) {
    Vec r;
    r = __builtin_mips5900_vsub(15, a, b, r);
    return r;
}
static inline Vec scale(Vec v, f32 factor) {
    Vec r;
    r = __builtin_mips5900_vmulf(15, v, factor, r);
    return r;
}
static inline Vec normalize(Vec v) {
    Vec r;
    r = __builtin_mips5900_vmul(15, v, v, r);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, r, 1));
    r = __builtin_mips5900_vmulf(15, v, inverse, r);
    return r;
}

/* Passes a level segment, five units to each side of the bone, to shadow_addUnderLine. It follows the bone's up axis,
   or the line between two other bones when that axis points too far up. */
extern "C" void monkeyModel_addShadow(Body *body) {
    Matrix bone;
    Name name;
    s128 direction;

    name = D_00706270;
    new (&bone) Matrix(Puppet_markMatrixByName(body, &name));
    if (bone.up[1] < 0.25f) {
        direction = (s128)bone.up.v;
    } else {
        Matrix other;
        name = D_00706290;
        Puppet_getNodeMatrixByName(&other, body, &name);
        /* matching device: hold the first position as a packed integer across the call. */
        s128 first = (s128)other.position.v;
        name = D_007062B0;
        Puppet_getNodeMatrixByName(&other, body, &name);
        Vec line = sub(other.position.v, (Vec)first);
        direction = (s128)line;
    }
    Vec half = scale(normalize((Vec)setY(direction, 0.0f)), 5.0f);
    shadow_addUnderLine(sub(bone.position.v, half), add(bone.position.v, half), 0, 0, 15.0f, 4.4f, 1.0f);
}
