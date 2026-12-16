#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef struct { u64 block[36] __attribute__((aligned(16))); } Params;
typedef struct {
    void *vt;
    Vec pos, scale;
    int a;
    u8 pad[12];
    int b;
    u8 pad2[12];
    Params params;
} Obj;
extern u8 D_006B4A60[];
void *_Znwj(u32);

Obj *func_00373764(const Params *src)
{
    /* matching device: VU constant register. */
    register Vec zero asm("vf0");
    Obj *p = _Znwj(0x170);
    p->scale = zero;
    p->pos = zero;
    p->vt = D_006B4A60;
    p->a = 0;
    p->b = 0;
    p->params = *src;
    return p;
}
