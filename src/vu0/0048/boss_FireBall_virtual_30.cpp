/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the VU0 builtins. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the constant VU0 vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Rows {
    u128 x, y, z, w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct Tuning {
    u8 pad0[0xB4];
    f32 markerRadius; /* 0xB4 */
};

struct boss_FireBall {
    u8 pad0[0xF0];
    u128 position; /* 0xF0 */
};

extern Tuning *D_00631638;

extern "C" {
void func_00285E60(const Rows *, f32, f32);
void func_00441F40(void *);
u128 func_0044BD80(u128, s32, f32); /* replace one lane of a vector */
}

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

/* One component of a packed vector. */
struct Lane {
    Vec4 *v;
    s32 i;
    Lane(Vec4 *v_, s32 i_) : v(v_), i(i_) {}
    void operator=(f32 value) const { v->q = func_0044BD80(v->q, i, value); }
};

static inline Rows Translate(u128 t)
{
    Rows m;
    func_00441F40(&m);
    v4sf xyz = (v4sf)t;
    v4sf w;
    w = __builtin_mips5900_vmove(7, xyz, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di zero = (v2di)(__int128_t)0;
    v2di last = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 y = (u128)__builtin_mips5900_pcpyud(last, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((v4si)y);
    u128 z = (u128)__builtin_mips5900_prot3w((v4si)x);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = (u128)w;
    return Rows(m);
}

/* Draws the actor's ground marker: its position at height zero. */
extern "C" void boss_FireBall_virtual_30(boss_FireBall *self)
{
    Vec4 ground = self->position;
    Lane(&ground, 1) = 0.0f;
    Rows m = Translate(ground.q);
    func_00285E60(&m, D_00631638->markerRadius, 1.0f);
}
