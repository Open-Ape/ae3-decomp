/* matching device: -Os -G0 -mvu0-use-vf1-vf31 enables VU registers. */
#include "common.h"
#include "mmi.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: access the architectural VU0 constant. */
register Vec unit asm("vf0");

/* Layout inferred from the name copy and two model vector loads. */
struct Name { u128 a, b; };
struct Model { u8 pad[0x40]; Vec position; u128 direction; };
struct Owner { u8 pad[0x14]; Model *model; };
struct Action { u8 pad[0x60]; Owner *owner; };
extern "C" {
extern u128 D_00707EA0, D_00707ED0;
extern Name D_00707EB0;
int func_00275ED4(Model *, s32);
s32 func_00277D0C(Model *, Name *, void *);
s32 func_00317610(u128, u128, s32);
}

extern "C" s32 func_005719AC(Action *self, u128 key, int arg)
{
    /* matching device: reuse the incoming pointer register for the owner. */
    register Owner *owner asm("a0") = self->owner;
    Model *m;
    if (!owner)
        goto noOwner;
    /* matching device: keep the owner in a0 through the null test. */
    asm("" : "+r"(owner));
    m = owner->model;
    if (EQ128(key, D_00707EA0)) {
        if (func_00275ED4(m, 0)) {
            Name name = D_00707EB0;
            func_00277D0C(m, &name, (void *)arg);
            return 1;
        }
        /* matching device: reserve the destination. The masks below overwrite all four lanes. */
        Vec y;
        asm("" : "=j"(y));
        y = __builtin_mips5900_vsub(13, unit, unit, y);
        y = __builtin_mips5900_vaddbc(2, unit, unit, 8, y);
        Vec offset = __builtin_mips5900_vmulf(15, y, 4.0f, y);

        u128 pos = (u128)__builtin_mips5900_vadd(15, m->position, offset, m->position);
        func_00317610(pos, m->direction, arg);
        return 1;
    }
    if (EQ128(key, D_00707ED0)) {
        /* matching device: load the position before the direction. */
        register u128 position asm("a0") = (u128)m->position;
        u128 dir;
        asm("lq %0,%1" : "=r"(dir) : "m"(m->direction), "r"(position));
        func_00317610(position, dir, arg);
        return 1;
    }
    return 0;
noOwner:
    /* matching device: retain the distinct null owner path. */
    asm volatile("" ::: "memory");
    return 0;
}
