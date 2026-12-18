#include "common.h"

extern const u128 D_006F90D0, D_006F90E0;

/* Layout inferred from the name copy and the two aligned slots before the code. */
typedef struct { u128 first, second; } Name;
typedef struct { Name name; u128 x, y, z, slots[2]; u16 code, flag; } Obj;

void func_00542A98(Obj *self, const Name *name, const u128 *x, const u128 *y, const u128 *z, u16 code)
{
    /* matching device: keep the array construction counter in t5. */
    register s32 count asm("t5");
    u128 vx = *x;
    u128 first = name->first;
    /* matching device: narrow the code before starting the empty slot loop. */
    count = 1;
    asm("" : "+r"(count) : "r"(code));
    self->x = vx;
    self->name.first = first;
    /* matching device: finish the first pair before fetching the next two quadwords. */
    asm("" ::: "memory");
    u128 vy = *y;
    u128 second = name->second;
    /* matching device: keep both inputs live until the second pair of stores. */
    asm("" : "+r"(second) : "r"(vy));
    self->y = vy;
    self->name.second = second;
    self->z = *z;
    do { --count; } while (count != -1);
    self->code = code;
    self->slots[0] = D_006F90D0;
    self->flag = 0;
    self->slots[1] = D_006F90E0;
}
