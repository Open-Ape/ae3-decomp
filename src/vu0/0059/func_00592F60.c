#include "m2c_ee_packed.h"
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

typedef long long v2di __attribute__((vector_size(16)));

/* matching device: pin the value to vf0. */
register v4sf vz asm("vf0");

static inline v4sf SetY(v4sf v, f32 y)
{
    u128 xy;
    /* matching device: select the EE pextlw instruction sequence. */
    __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"((v4si)v));
    return (v4sf)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)xy);
}

/* Field locations follow the vector loads and counter update. */
typedef struct {
    u8 pad[0xD0];
    v4si offset;
    v4sf direction;
    u8 gap[0x510];
    v4sf position;
} Transform;
typedef struct {
    u8 pad[0x20];
    Transform *transform;
    u8 gap[0x144];
    void *target;
    s32 count;
} Timer;
u32 BulletEntity_mgc_wave_create(void *, v4sf, v4sf);

s32 func_00592F60(Timer *self)
{
    s32 count = self->count - 1;
    /* matching device: allow the two packs to issue around the counter store. */
    __asm__("sw %1,%0" : "=m"(self->count) : "r"(count));
    Transform *m = self->transform;
    s128 xy = m2c_ee_ppacw_bits(3.0f, 0.0f);
    s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
    m->offset = (v4si)m2c_ee_ppacw(zw, xy);
    if (count == 0)
    {
        v4sf d = SetY(m->direction, -0.1f);
        /* matching device: hold the squared length in vf3. */
        register v4sf squared asm("vf3") = __builtin_mips5900_vmul(15, d, d, d);
        squared = __builtin_mips5900_vaddbc(11, squared, squared, 2, squared);
        squared = __builtin_mips5900_vaddbc(15, squared, squared, 4, squared);
        f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, squared, 1));
        v4sf unit = __builtin_mips5900_vmulf(15, d, inv, squared);
        v4sf delta = __builtin_mips5900_vmulf(15, unit, 8.0f, unit);
        v4sf pos = __builtin_mips5900_vadd(15, m->position, delta, unit);
        BulletEntity_mgc_wave_create(self->target, pos, unit);
    }
    return 0;
}
