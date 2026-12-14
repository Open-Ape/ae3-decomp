#include "common.h"

typedef union { s128 q; f32 v[4]; } Vec;
void func_003BD2E0(s128 *, s128 *);
void func_003C2548(Vec *, s32, Vec *, s32, s32);

void func_003C27E8(Vec *self, s32 a, s128 *v, s32 b, s32 c)
{
    Vec tmp;
    func_003BD2E0(&tmp.q, v);
    tmp.v[3] += self->v[3];
    func_003C2548(self, a, &tmp, b, c);
}
