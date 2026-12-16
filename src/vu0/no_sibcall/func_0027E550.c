/* matching device: -fno-optimize-sibling-calls preserves the instruction order. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef struct {
    u8 pad[0x60];
    u128 data[2];
    v4sf value;
    v4sf step;
    s32 fieldA0;
} Object;

s32 func_0027E470(void *, void *);
/* matching device: pass the 128-bit remainder directly from VU0. */
void func_0026B1E0(s32, s32, s32, v4sf);

void func_0027E550(Object *p, void *arg)
{
    s32 handle = func_0027E470(p, arg);
    if (handle) {
        v4sf sum = __builtin_mips5900_vadd(15, p->value, p->step, sum);
        v4sf i = __builtin_mips5900_vftoi0(15, sum, i);
        v4sf f = __builtin_mips5900_vitof0(15, i, f);
        v4sf frac = __builtin_mips5900_vsub(15, sum, f, sum);
        p->value = frac;

        func_0026B1E0(handle, (s32)p->data, p->fieldA0, frac);
    }
}
