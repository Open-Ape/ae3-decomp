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
extern u8 OrderValue_vtable[];
void *_Znwj(u32);

/* Makes the order that changes the moving value of an object, with the wanted command and its arguments. */
Obj *OrderValue_create(const Params *src)
{
    /* matching device: VU constant register. */
    register Vec zero asm("vf0");
    Obj *p = _Znwj(0x170);
    p->scale = zero;
    p->pos = zero;
    p->vt = OrderValue_vtable;
    p->a = 0;
    p->b = 0;
    p->params = *src;
    return p;
}
