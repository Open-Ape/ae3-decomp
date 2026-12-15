#include "common.h"

typedef struct { void *fn; s32 delta; } Pmf_00207CF4;
typedef struct {
    void *vt;
    void *owner;
    Pmf_00207CF4 cb;
    u8 b10;
    u8 b11;
    s32 m14;
    f32 f18;
} Obj_00207CF4;

extern void *_Znwj(u32);
extern void func_004D7CA8(void);
extern u8 D_006AD980[];
static const Pmf_00207CF4 D_006DEDA0_k = { (void *)func_004D7CA8, 0 };

Obj_00207CF4 *func_00207CF4(void *owner, u8 flag)
{
    Obj_00207CF4 *o = _Znwj(0x1C);
    o->f18 = -1.0f;
    o->vt = D_006AD980;
    o->owner = owner;
    o->cb = D_006DEDA0_k;
    o->b10 = flag;
    o->m14 = 0;
    o->b11 = 0;
    return o;
}
