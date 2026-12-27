#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the unit row of the matrices. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Row;
extern "C" u128 simd_Vector_with(u128, s32, f32);

/* A reference to one lane of a row. */
struct Lane {
    Row *const row;
    const s32 index;
    Lane(Row *r, s32 i) : row(r), index(i) {}
    operator f32() const;
    void set(f32 value) const;
    void operator=(f32 value) const;
};
struct Row {
    u128 q;
    void put(u128 v) { q = v; }
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    u128 t;
    /* matching device: keep the shift latency before extracting a lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(row->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

static inline u128 setLane(u128 q, s32 index, f32 value)
{
    index *= 4;
    s32 shift = 16 - index;
    Pair mask;
    /* matching device: build a mask with only its low word set. */
    asm("por %0,$0,$0\n\tlui %0,0xffff\n\tdsrl32 %0,%0,0" : "=r"(mask));
    Pair word;
    /* matching device: isolate the low word of the scalar. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: keep the shift latency and rotate the word and the mask into the lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(word), "+r"(mask) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (Pair)(u128)0);
    return (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Pair)q, mask), word);
}

/* The first lane update is expanded in place; the others call the shared copy. */
inline void Lane::operator=(f32 value) const { row->q = simd_Vector_with(row->q, index, value); }
inline void Lane::set(f32 value) const
{
    row->q = setLane(row->q, index, value);
}

struct Matrix {
    Row x, y, z, w;
    void set4(u128 x_, u128 y_, u128 z_, u128 w_) { x.put(x_); y.put(y_); z.put(z_); w.put(w_); }
};

/* Layout inferred from the integration steps: the inertia of a box and its inverse. */
struct Body {
    Row rotation, position;
    Matrix inertia, inverse;
    u8 padA0[0x60];
    f32 mass;
};

/* Sets the mass and the resistance to turning of a solid box with the given width, height and depth. */
extern "C" void RigidBody_setBoxMass(Body *self, f32 mass, f32 width, f32 height, f32 depth)
{
    self->mass = mass;
    s128 w_ = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y_ = m2c_ee_pcpyud(w_, 0);
    s128 x_ = m2c_ee_prot3w(y_);
    s128 z_ = m2c_ee_prot3w(x_);
    self->inertia.w.put(w_);
    self->inverse.w.put(w_);
    self->inertia.x.put(x_);
    self->inverse.x.put(x_);
    self->inertia.y.put(y_);
    self->inverse.y.put(y_);
    self->inertia.z.put(z_);
    self->inverse.z.put(z_);
    width *= width;
    height *= height;
    depth *= depth;
    self->inertia.x[0].set(mass * (height + depth) * 0.08333333f);
    self->inertia.y[1] = mass * (width + depth) * 0.08333333f;
    self->inertia.z[2] = self->mass * (width + height) * 0.08333333f;
    self->inverse.x[0] = 1.0f / self->inertia.x[0];
    self->inverse.y[1] = 1.0f / self->inertia.y[1];
    self->inverse.z[2] = 1.0f / self->inertia.z[2];
}
