/* matching device: enable VU0 and use -fforce-addr for the lane addresses. */
#include "m2c_ee_packed.h"
typedef float Vec __attribute__((vector_size(16)));
extern "C" u128 getPlayerPosition();

extern "C" {
f32 simd_Vector_get(u128, s32);
u128 simd_Vector_with(u128, s32, f32);
}
struct Lane {
    u128 *vec;
    s32 axis;

    Lane() {}
    operator f32() const { return simd_Vector_get(*vec, axis); }
    void set(f32 f) { u128 *p = vec; *p = simd_Vector_with(*p, axis, f); }
};
struct Object {
    u8 pad[0xA0];
    u8 keep[3];
    f32 a[3], b[3];
    u8 padBC[0x74];
    u128 origin, offset;
};

static inline bool nonzero(const f32 *v)
{
    return v[0] != 0.0f || v[1] != 0.0f || v[2] != 0.0f;
}

/* Computes where the limited camera stands and what it looks at: it follows the player only along the axes that are
 * allowed. */
extern "C" void LimitCameraEntity_computeView(Object *self, Vec *a, Vec *b)
{
    Lane dx, sx, dy, sy, dz, sz;
    u128 base = getPlayerPosition();
    u128 offset;
    if (nonzero(self->a)) {
        /* matching device: pack three scalar coordinates with zero W. */
        offset = m2c_ee_vec4_bits(self->a[0], self->a[1], self->a[2], 0.0f);
    } else {
        offset = self->offset;
    }
    if (!self->keep[0]) {
        dx.vec = &base;
        sx.vec = &self->origin;
        dx.axis = 0;
        sx.axis = 0;
        dx.set(sx);
    }
    if (!self->keep[1]) {
        dy.vec = &base;
        sy.vec = &self->origin;
        dy.axis = 1;
        sy.axis = 1;
        dy.set(sy);
    }
    if (!self->keep[2]) {
        dz.vec = &base;
        sz.vec = &self->origin;
        dz.axis = 2;
        sz.axis = 2;
        dz.set(sz);
    }
    Vec first = __builtin_mips5900_vadd(15, (Vec)base, (Vec)offset, (Vec)base);
    /* matching device: pack the three scalar coordinates with zero W. */
    Vec end = (Vec)m2c_ee_vec4_bits(self->b[0], self->b[1], self->b[2], 0.0f);
    *a = (Vec)first;
    Vec last = __builtin_mips5900_vadd(15, (Vec)base, end, (Vec)base);
    *b = (Vec)last;
}
