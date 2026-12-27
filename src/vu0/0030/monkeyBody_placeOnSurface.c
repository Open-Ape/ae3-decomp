/* matching device: enable VU0 for the vertical offset. */
#include "common.h"
#include "m2c_macros.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: combine the updated low half with the original high half. */
static inline s128 SetY(s128 p, f32 y)
{
    s128 lo;
    /* matching device: replace Y and retain the X lane of p. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    Pair hi = __builtin_mips5900_pcpyud((Pair)p, (Pair)p);
    return (s128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

typedef float Vec __attribute__((vector_size(16)));
/* The call writes a point followed by an object pointer at offset 0x10. */
typedef struct { s128 point; void *object; } Hit;
/* matching device: vf0 supplies zero and one. */
register Vec unit asm("vf0");
f32 monkey_getWaterHeight(u128);
void Puppet_setPosition(void *, s128 *);
Words MonkeyGround_findSmoothly(Hit *, Words);

/* Moves a walking or swimming monkey to a point, at the height of the ground or the water; returns the surface under
 * it for the footsteps, 0 in water. */
void *monkeyBody_placeOnSurface(void *self, s128 input)
{
    Hit hit;
    void *owner = M2C_FIELD(self, void **, 0x14);
    s128 current = M2C_FIELD(owner, s128 *, 0x40);
    if (M2C_FIELD(self, s32 *, 0x40) == 1) {
        Vec up;
        /* matching device: define XZW and then Y of the scratch vector. */
        asm("" : "=j"(up));
        up = __builtin_mips5900_vsub(13, unit, unit, up);
        up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
        up = __builtin_mips5900_vmulf(15, up, 3.0f, up);
        Vec p = __builtin_mips5900_vsub(15, (Vec)current, up, up);
        s128 output = SetY(input, monkey_getWaterHeight((u128)p));
        Puppet_setPosition(owner, &output);
        return 0;
    } else {
        Words r = __builtin_mips5900_prot3w((Words)current);
        f32 y;
        /* matching device: extract the low word after the rotation. */
        asm("sll %0,%1,0" : "=r"(y) : "r"(r));
        s128 output = (s128)MonkeyGround_findSmoothly(&hit, (Words)SetY(input, y));
        Puppet_setPosition(owner, &output);
        return hit.object;
    }
}
