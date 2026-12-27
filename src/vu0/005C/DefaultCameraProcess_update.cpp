/* matching device: -mvu0-use-vf1-vf31 for the vector operations. */
#include "m2c_ee_packed.h"
typedef float Vec __attribute__((vector_size(16)));
/* matching device: use the unit W lane as the numerator of the reciprocal square root. */
register Vec unit asm("vf0");

/* Positions and offsets inferred from the two vector sums. */
struct Obj { u8 pad[0x30]; s128 pos; };
struct Offset { f32 x, y, z; };
struct Self {
    u8 pad[0x10];
    Vec from, to;
    u8 pad30[0x20];
    Offset src, dest;
    u8 gap[8];
    u8 link[0x20];
    f32 height;
};
extern "C" {
Obj *getPlayer();
Obj *entities_find(void *);

/* Calculates the view each frame: 90 units behind the player, at the fixed height y_fix, looking at the object named
 * in look_at_target. */
void DefaultCameraProcess_update(Self *self)
{
    s128 pos = getPlayer()->pos;
    /* matching device: replace the Y component via pextlw. */
    s128 lo;
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(self->height), "r"(pos));
    pos = m2c_ee_pcpyld(m2c_ee_pcpyud(pos, pos), lo);
    Obj *obj = entities_find(self->link);
    Vec base = (Vec)obj->pos;
    /* matching device: build the point from two packed pairs of float words. */
    f32 destX = self->dest.x;
    s128 xy = m2c_ee_ppacw_bits(self->dest.y, destX);
    Vec dest = (Vec)m2c_ee_ppacw(m2c_ee_ppacw_bits(1.0f, self->dest.z), xy);
    /* matching device: finish packing the destination before starting the source. */
    __asm__("" : "+r"(self) : "j"(dest));
    /* matching device: hold the source X word in t4 across the first sum. */
    register f32 sourceX asm("t4") = self->src.x;
    /* matching device: load source X before adding the destination. */
    __asm__("" : "+j"(base) : "r"(sourceX));
    /* matching device: keep the destination sum in vf1. */
    register Vec to asm("vf1") = __builtin_mips5900_vadd(15, base, dest, base);
    xy = m2c_ee_ppacw_bits(self->src.y, sourceX);
    Vec src = (Vec)m2c_ee_ppacw(m2c_ee_ppacw_bits(1.0f, self->src.z), xy);
    /* matching device: keep the input position in vf2. */
    register Vec from asm("vf2") = __builtin_mips5900_vadd(15, (Vec)pos, src, (Vec)pos);
    self->to = to;

    /* matching device: reuse vf1 for the displacement before squaring it. */
    register Vec delta asm("vf1") = __builtin_mips5900_vsub(15, from, to, from);
    Vec d = __builtin_mips5900_vmul(15, delta, delta, delta);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    /* matching device: normalize the displacement in vf3. */
    register Vec direction asm("vf3") = __builtin_mips5900_vmulf(15, delta, q, d);
    /* matching device: put the scale in vf1 for the X-lane product. */
    register Vec scale asm("vf1") = __builtin_mips5900_vpromotef(90.0f);
    Vec step = __builtin_mips5900_vmulbc(15, direction, scale, 1, scale);
    self->from = __builtin_mips5900_vadd(15, from, step, from);
}
}
