/* matching device: -mvu0-use-vf1-vf31 enables the two vector adds. */
#include "game/entity/SaruCar2Entity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* The query tests a vertical segment and returns a point when valid. */
struct Ground { s128 point; u8 pad[0x1C]; u8 valid; };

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
void LineHit_construct(Ground *, s128, s128, s32, s32, s32);
void SaruCar2Entity_touchNearby(SaruCar2Entity *);

void SaruCar2Entity_interact(SaruCar2Entity *self)
{
    Ground hit;
    s128 start = self->position;
    Vec p = (Vec)start;
    Vec up = (Vec)m2c_ee_vec4_bits(0.0f, 15.0f, 0.0f, 1.0f);
    Vec down = (Vec)m2c_ee_vec4_bits(0.0f, -15.0f, 0.0f, 1.0f);
    Vec from = __builtin_mips5900_vadd(15, p, up, p);
    Vec to = __builtin_mips5900_vadd(15, p, down, p);
    self->groundKnown = true;
    LineHit_construct(&hit, point((s128)from), point((s128)to), 0, 0, 0);
    (Vec &)self->ground = (Vec)(hit.valid ? point(hit.point) : setY(start, -120.0f));
    SaruCar2Entity_touchNearby(self);
}
}
