#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

typedef struct { u8 pad[0x10]; v4sf q10; f32 f20; u8 pad2[0xC]; v4sf q30; v4sf q40; } S;
extern f32 D_00635488;

void func_00108148(S *p) {
    f32 t = p->f20;
    if (t != 0.0f) {
        f32 k = D_00635488;
        v4sf d;
        f32 n;
        d = __builtin_mips5900_vmulf(15, p->q40, k, d);
        n = t - k;
        p->f20 = n;
        p->q10 = __builtin_mips5900_vadd(15, p->q10, d, p->q10);
        if (n <= 0.0f) {
            *(u128 *)&p->q40 = 0;
            p->f20 = 0.0f;
            *(u128 *)&p->q10 = *(u128 *)&p->q30;
        }
    }
}
