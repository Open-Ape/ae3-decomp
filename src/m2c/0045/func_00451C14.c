#include "common.h"

typedef struct {
    u8 pad0[0xDC];
    s32 fDC;
    void *fE0;
} Target;

Target *entities_find_0020B130(void *);
s32 func_0010F894(void *);

typedef struct {
    u8 pad0[0x10];
    u8 f10[0x10];
} Obj;

s32 func_00451C14(Obj *p)
{
    Target *t;

    if (entities_find_0020B130(p->f10) == 0) {
        return 0;
    }
    t = entities_find_0020B130(p->f10);
    if (t->fDC != 0) {
        return t->fDC;
    }
    if (t->fE0 != 0) {
        return func_0010F894(t->fE0);
    }
    return 0;
}
