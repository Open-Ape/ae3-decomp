#include "common.h"
#include "m2c_ee_packed.h"
#include "m2c_macros.h"

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    void operator=(f32 f) const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

extern "C" u128 func_0044BD80(u128, s32, f32);

inline void ElemRef::operator=(f32 f) const
{
    p->q = func_0044BD80(p->q, i, f);
}

typedef float Vec __attribute__((vector_size(16)));
extern "C" void func_00285F58(s128, s128, s32, f32, f32);
extern "C" void boss_ThrowObject_006A4900_doPreDraw(void *self)
{
    Vec4 a, b;
    /* matching device: pack the displacement before transferring to VU0. */
    Vec offset = (Vec)m2c_ee_vec4_bits(0.0f, 200.0f, 0.0f, 0.0f);
    Vec pos = M2C_FIELD(self, Vec *, 0xF0);
    Vec end = __builtin_mips5900_vsub(15, pos, offset, pos);
    M2C_FIELD(self, Vec *, 0x30) = pos;
    a.q = (u128)pos;
    b.q = (u128)end;
    a[3] = 12.0f;
    b[3] = 15.0f;
    func_00285F58(a.q, b.q, (s32)self, 1.0f, 0.0f);
}
