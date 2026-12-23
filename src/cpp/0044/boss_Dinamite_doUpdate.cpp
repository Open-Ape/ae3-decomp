#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* matching device: replace the last word with the homogeneous point coordinate. */
static inline s128 Point(s128 v)
{
    v4si zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(1.0f), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (s128)__builtin_mips5900_pcpyld((v2di)zw, (v2di)v);
}

/* Fields inferred from the state switch and transform accesses. */
struct boss_Dinamite {
    u8 pad[0x58];
    s32 state;
    u8 gap[0x80];
    void *handle;
    u8 reserved[0x110];
    s128 position;
    u8 gap200[0x14];
    u8 effect[4];
};
struct Matrix { s128 row[4]; };

extern "C" {
extern const char D_006B9800[];
void func_0044C618(boss_Dinamite *);
void func_0044C7E4(boss_Dinamite *);
void func_0044CCB4(boss_Dinamite *);
s32 func_001651E4(void *);
Matrix *func_001652A8(void *);
Matrix func_00105710(void *, const char *);

void boss_Dinamite_doUpdate(boss_Dinamite *self)
{
    switch (self->state) {
    case 0: break;
    case 1: func_0044C618(self); break;
    case 2: func_0044C7E4(self); break;
    case 3: func_0044CCB4(self); break;
    }
    if (func_001651E4(self->effect)) {
        s128 *pos = &self->position;
        *pos = !self->handle ? Pack(0.0f, 0.0f, 0.0f, 0.0f)
                             : func_00105710(self->handle, D_006B9800).row[3];
        func_001652A8(self->effect)->row[3] = Point(self->position);
    }
}
}
