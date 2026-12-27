/* matching device: enable VU0 for the horizontal direction and length. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: use vf0.w for the reciprocal square root. */
register Vec unit asm("vf0");

typedef struct {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x80];
    s128 direction;
    u8 padF0[0x38B];
    u8 busy;
} Actor;

typedef struct { u8 pad[0x30]; Vec pos; } Target;
typedef struct { u8 pad[0x40]; Actor *actor; } Owner;
typedef struct { u32 field; Owner *owner; } State;

f32 PlayerBody_getLeftLength(Actor *);
s32 PlayerBody_hasInput(Actor *, s32);
s32 PlayerBody_drivesCar(Actor *);
Target *rcCar_getCar(void);
Target *getGenie(void);

static inline s128 SetY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert the height between X and the high doubleword. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

s128 PlayerCameraTarget_findDirection(State *self)
{
    Actor *a = self->owner->actor;
    s128 result = a->direction;
    if (!a->busy && PlayerBody_getLeftLength(a) == 0.0f && !PlayerBody_hasInput(a, 25)) {
        Target *target = 0;
        if (PlayerBody_drivesCar(a))
            target = rcCar_getCar();
        if (!target)
            target = getGenie();
        if (target) {
            Vec pos = (Vec)SetY(a->position, a->height);
            Vec delta = __builtin_mips5900_vsub(15, target->pos, pos, pos);
            s128 horizontal = SetY((s128)delta, 0.0f);
            /* matching device: keep the first copy for the length in vf1. */
            register Vec flat asm("vf1") = (Vec)horizontal;
            /* matching device: load the direction and its length operand separately. */
            asm("" : "+r"(horizontal) : "j"(flat) : "t6");
            static const f32 limit = 150.0f;
            /* matching device: prepare the limit address before copying the direction to vf3. */
            register const f32 *threshold asm("t6") = &limit;
            register Vec dir asm("vf3");
            asm("qmtc2 %3,%0" : "=j"(dir), "+r"(threshold), "+j"(flat) : "r"(horizontal));
            /* matching device: vf2 accumulates the squared length. */
            register Vec sq asm("vf2") = __builtin_mips5900_vmul(15, flat, flat, flat);
            /* matching device: keep the input live until all four products are written. */
            asm("" : "+j"(sq) : "j"(flat));
            sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
            sq = __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
            /* matching device: keep the vector transfer and scalar shift in t5. */
            register s128 low asm("t5") = (s128)sq;
            f32 d;
            /* matching device: the squared length occupies the low word. */
            asm("sll %0,%1,0" : "=r"(d) : "0"(low));
            if (__builtin_sqrtf(d) < *threshold) {
                f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
                result = (s128)__builtin_mips5900_vmulf(15, dir, inv, dir);
            }
        }
    }
    return result;
}
