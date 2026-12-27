#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline u128 Q(v4si a) { return (u128)a; }

/* matching device: pack and rotate the replacement w lane. */
static inline v4si SetW(v4si v, f32 w)
{
    v4si tmp;
    __asm__("ppacw %0,%1,%2" : "=r"(tmp) : "r"(w), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (v4si)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
}

struct Body_001A6928 {
    u8 pad0[0x40];
    u128 pos;
};
struct Obj_001A6928 {
    u8 pad0[0x4];
    Body_001A6928 *body;
    u8 pad1[0x10 - 0x8];
    u128 unk10;
    u128 unk20;
    u128 unk30;
    u8 unk40[0x54 - 0x40];
    u8 unk54[0x68 - 0x54];
    f32 unk68;
    f32 unk6C;
    u8 unk70;
    s32 unk74;
    f32 unk78;
};

extern "C" f32 D_0063F3D8;
extern "C" f32 D_0063F3E0;
extern "C" f32 D_0063F3E4;
extern "C" void SpeedCurve_set(void *, f32, f32, f32);

/* Sets the attack origin and both speed curves and resets timing for the first leg. */
extern "C" void enemy_Attack_setArc(Obj_001A6928 *self, f32 a, f32 b)
{
    u128 pos = self->body->pos;
    /* matching device: preserve the neighboring load and store order. */
    __asm__("" : "+r"(pos) : : "memory");
    /* matching device: keep the homogeneous coordinate in t6. */
    register f32 w asm("t6") = 1.0f;
    u128 p1 = Q(SetW((v4si)pos, w));
    self->unk10 = pos;
    self->unk20 = p1;
    self->unk30 = p1;
    self->unk68 = a;
    self->unk6C = b;
    self->unk78 = D_0063F3D8;
    SpeedCurve_set(self->unk40, a, 400.0f, 400.0f);
    SpeedCurve_set(self->unk54, b * 2.0f, D_0063F3E0, D_0063F3E4);
    self->unk74 = 0;
    self->unk70 = 0;
}
