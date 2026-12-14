#include "m2c_ee_packed.h"

#include "m2c_macros.h"

M2C_UNK *func_0027219C(void *);
typedef struct { int pad; int *ids; int count; } List;

void func_004C2EAC(List *self, int id) {
    s128 *v = (s128 *)func_0027219C((void *)id);
    /* matching device: reduce the second comparison to the byte flag used by the branch */
    s32 empty = 0;
    if (m2c_ee_eq128(v[0], 0)) {
        s64 eq = m2c_ee_eq128(v[1], 0);
        asm("sltu %0,$0,%1" : "=r"(empty) : "r"(eq));
    }
    if (!(u8)empty)
        self->ids[self->count++] = id;
}
