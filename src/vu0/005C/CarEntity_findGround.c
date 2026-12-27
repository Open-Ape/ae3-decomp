/* matching device: -mvu0-use-vf1-vf31 enables the vector additions. */
#include "m2c_ee_packed.h"
#include "game/entity/CarEntity.h"

typedef float Vec __attribute__((vector_size(16)));

/* The call writes a position at offset zero and a success byte at 0x2C. */
typedef struct {
    s128 position;
    u8 pad[0x1C];
    u8 hit;
} Result;

void LineHit_construct(Result *, s128, s128, s32, s32, s32);

static inline s128 point(s128 v)
{
    s128 pair = m2c_ee_ppacw_bits(0x3F800000, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(pair), v);
}

/* Looks for the floor within 15 units above and below a point and keeps the place that was hit; the result says
 * whether there is a floor. */
s32 CarEntity_findGround(CarEntity *self, s128 position)
{
    Result result;
    Vec base = (Vec)position;
    s32 zero = 0;
    /* matching device: share the upper pair in t7 between the two offsets. */
    register s128 high asm("t7") = m2c_ee_ppacw_bits(0x3F800000, zero);
    Vec up = (Vec)m2c_ee_ppacw_bits(high, m2c_ee_ppacw_bits(0x41700000, zero));
    s128 top = (s128)__builtin_mips5900_vadd(15, base, up, base);
    /* matching device: build the upper endpoint in the first vector argument register. */
    register s128 rotated asm("a1") = m2c_ee_prot3w(m2c_ee_ppacw_bits(0x3F800000, top));
    s128 upper;

    /* matching device: keep the -15.0f bits and the packed low pair in separate registers. */
    s32 down = 0xC1700000;
    register s128 low asm("t5");
    __asm__("ppacw %0,%1,%2" : "=r"(low) : "r"(down), "r"(zero));
    Vec offset = (Vec)m2c_ee_ppacw(high, low);
    /* matching device: transfer the offset before completing the upper endpoint. */
    __asm__("pcpyld %0,%1,%2" : "=r"(upper) : "r"(rotated), "r"(top), "j"(offset));
    /* matching device: add in the offset register and return the lower endpoint through t7. */
    Vec sum;
    __asm__("vadd.xyzw %0,%1,%2" : "=j"(sum) : "j"(base), "0"(offset));
    s128 bottom = (s128)sum;
    LineHit_construct(&result, upper, point(bottom), 0, 0, 0);
    s32 hit = 1;
    if (result.hit)
        self->ground = point(result.position);
    else
        hit = 0;
    return hit;
}
