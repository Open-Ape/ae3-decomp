#include "common.h"
#include "m2c_macros.h"
#include "game/entity/SaruCar2Entity.h"

typedef float Vec __attribute__((vector_size(16)));

void collision_addSphere(s32, s128, f32, s32, s32);
u128 getPlayerPosition(void);
f32 Vector_dot(s128, s128);

static inline s128 subtract(s128 a, s128 b)
{
    Vec x = (Vec)a;
    Vec y = (Vec)b;
    return (s128)__builtin_mips5900_vsub(15, x, y, x);
}

static inline f32 square_root(f32 x)
{
    f32 result;
    /* matching device: keep the two delay instructions before the EE square root. */
    __asm__ volatile("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(result) : "f"(x));
    return result;
}

/* Registers the body of an active car and, near the player, its four wheels for the collisions of this frame; called
 * before drawing. */
/* matching device: enable VU0 registers and keep the last call before the epilogue. */
void SaruCar2Entity_addCollision(SaruCar2Entity *self)
{
    if (self->active) {
        s128 position = self->position;
        s128 delta = subtract(position, getPlayerPosition());
        s32 index = 0;

        if (square_root(Vector_dot(delta, delta)) < 350.0f) {
            do {
                s32 current = index;
                f32 radius = 15.0f;
                void *record;

                /* matching device: stage the radius before calculating the record address. */
                __asm__("" : "+f"(radius));
                /* matching device: use the old index for the address and advance it before the call. */
                __asm__("addu %0,%2,%3\n\taddiu %1,%1,1"
                        : "=r"(record), "+r"(index)
                        : "r"(index * 0x210), "r"(self));
                collision_addSphere(4, M2C_FIELD(record, s128 *, 0x2F0), radius, (s32)self, current);
            } while (index < 4);
        }
        collision_addSphere(1, self->position, 30.0f, (s32)self, 0);
    }
}
