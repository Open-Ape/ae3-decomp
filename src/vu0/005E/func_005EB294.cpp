/* matching device: -mvu0-use-vf1-vf31 enables the two vector adds. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* The query tests a vertical segment and returns a point when valid. */
struct Hit { s128 point; u8 pad[0x1C]; u8 valid; };
struct Self {
    u8 pad[0x30];
    s128 pos;
    u8 pad40[0x250];
    s128 point;
    u8 pad2A0[0x20];
    bool active;
};

/* matching device: rebuild the upper pair with a unit W. */
static inline s128 point(s128 p)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, p)), p);
}

/* matching device: replace the Y component while preserving the other three lanes. */
static inline s128 setY(s128 p, f32 y)
{
    s128 low;
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(p));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(p, p), low);
}

extern "C" {
void func_0029023C(Hit *, s128, s128, s32, s32, s32);
void func_005ED148(Self *);

void func_005EB294(Self *self)
{
    Hit hit;
    s128 start = self->pos;
    Vec p = (Vec)start;
    Vec up = (Vec)m2c_ee_vec4_bits(0.0f, 15.0f, 0.0f, 1.0f);
    Vec down = (Vec)m2c_ee_vec4_bits(0.0f, -15.0f, 0.0f, 1.0f);
    Vec from = __builtin_mips5900_vadd(15, p, up, p);
    Vec to = __builtin_mips5900_vadd(15, p, down, p);
    self->active = true;
    func_0029023C(&hit, point((s128)from), point((s128)to), 0, 0, 0);
    self->point = hit.valid ? point(hit.point) : setY(start, -120.0f);
    func_005ED148(self);
}
}
