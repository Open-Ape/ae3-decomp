#include "m2c_ee_packed.h"

#include "m2c_macros.h"

M2C_UNK *func_0027219C(void *);
typedef struct { int pad; int count; } List;
typedef struct { void *vt; int id; _Bool found; } Visitor;
extern char D_006AAA88[], D_006AAA70[];
extern void *D_00649D60;
void func_0027242C(void *, Visitor *);
void func_004C28E8(Visitor *);

void func_004C2F70(List *self, int id) {
    s128 *v = (s128 *)func_0027219C((void *)id);
    /* matching device: reduce the second comparison to the byte flag used by the branch */
    s32 empty = 0;
    if (m2c_ee_eq128(v[0], 0)) {
        s64 eq = m2c_ee_eq128(v[1], 0);
        asm("sltu %0,$0,%1" : "=r"(empty) : "r"(eq));
    }
    if ((u8)empty) {
        Visitor v;
        v.id = id;
        v.found = 0;
        v.vt = D_006AAA88;
        func_0027242C(D_00649D60, &v);
        if (v.found)
            ++self->count;
        v.vt = D_006AAA70;
        func_004C28E8(&v);
    }
}
