#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
static inline v4si SetY(v4si v, f32 y)
{
    v4si low;
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    return (v4si)__builtin_mips5900_pcpyld(hi, (v2di)low);
}

struct O { void *vt; };
struct S { v4si q0; u8 pad[0x130]; s32 i140; f32 f144; u8 pad2[4]; O *p14C; };
extern "C" {
extern signed char D_00732570;
extern O D_00732578;
extern u8 D_006AA848[];
void func_001865F8(S *);

void func_001863A0(S *s, s32 a, v4si *v, f32 f)
{
    v4si t = SetY(*v, 0.0f);
    s->i140 = a;
    s->q0 = t;
    s->f144 = f;
    func_001865F8(s);
    if (!D_00732570) {
        D_00732578.vt = D_006AA848;
        D_00732570 = 1;
    }
    s->p14C = &D_00732578;
}
}
