#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
/* matching device: VU constant vector */
register v4sf vz asm("vf0");

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

struct Self {
    u8 pad0[0x210];
    s128 q210;
    v4sf v220, v230;
    u8 pad240[0x100];
    v4sf v340;
    u8 pad350[0x3A4];
    s32 flags;
    u8 pad6F8[8];
    s32 s700;
    u8 pad704[0x18];
    f32 timer;
    u8 pad720[0xC];
    f32 duration, f730, weight;
    u8 pad738[8];
    void (*next)(Self *);
#ifndef VERSION_SCPS_15096
    u8 pad744[12];
    f32 scale;
#endif
};

extern "C" {
extern const char D_006FEE80[];
extern Name D_006FF260, D_006FF280, D_006FF2A0;
extern f32 D_00635488;
void func_002BD3D8(Name, s32);
void func_002DD880(Self *);
f32 func_0054F6A4(Self *, Name, f32, f32) throw();
s32 func_0036252C(const Name &, s128, s32, s32, s32, s32, s32, f32);
}

static inline f32 Dot(v4sf a, v4sf b)
{
    v4sf d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    /* matching device: lane extract */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(d));
    return x;
}

static inline v4sf UnitZ()
{
    v4sf v = __builtin_mips5900_vsub(11, vz, vz, v);
    return __builtin_mips5900_vaddbc(4, vz, vz, 8, v);
}

extern "C" void func_002E1234(Self *self)
{
    if (self->timer == 0) {
        self->duration = func_0054F6A4(self, D_006FF260, 1.0f, 0);
        self->duration -= D_00635488;
        func_0036252C(Name(D_006FEE80), self->q210, 64, 64, 0, 0, 0, 1.0f);
    }
#ifdef VERSION_SCPS_15096
    f32 k = D_00635488 * 2.0f / self->duration;
#else
    f32 k = D_00635488 * 2.0f / self->duration * self->scale;
#endif
    self->timer += D_00635488;
    self->flags |= 0x321;
    self->s700 = 7;
    self->v230 = __builtin_mips5900_vsub(15, self->v230, __builtin_mips5900_vmulf(15, self->v340, k, self->v340), self->v230);
    if (self->timer >= self->duration) {
        self->timer = 0;
        self->flags |= 0x10;
        self->flags &= ~0x08000000;
        self->next = func_002DD880;
        if (Dot(self->v340, UnitZ()) > 0.1f)
            func_002BD3D8(D_006FF280, 0);
        else
            func_002BD3D8(D_006FF2A0, 1);
    }
}
