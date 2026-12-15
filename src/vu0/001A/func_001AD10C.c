#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

typedef struct { s32 f0; u8 pad[8]; s32 iC; u8 pad2[4]; s32 f14; s32 f18; u8 pad3[0x24]; v4sf q40; v4sf q50; } S;
void func_001ACE8C(S *, v4sf *);

void func_001AD10C(S *p) {
    if (p->f0 != 0) {
        v4sf z;
        z = __builtin_mips5900_vsub(15, vz, vz, z);
        z = __builtin_mips5900_vsub(15, z, p->q40, z);
        p->q50 = __builtin_mips5900_vmulf(15, z, (f32)p->iC, z);
        func_001ACE8C(p, &p->q50);
        p->f18 = 0;
        p->f14 = 2;
    }
}
