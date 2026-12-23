#include "common.h"

typedef struct { int first, second; } State;
typedef struct { u8 pad[0x48C]; int flags; } Owner;
typedef struct {
    u8 pad[0x20];
    Owner *owner;
    u8 pad24[8];
    State state;
    void *f34;
} Obj;

extern const State D_0070E640;
int func_003343EC(Owner *, void *);
void func_00351324(Obj *, int);
int func_00351218(Obj *);

int func_00599630(Obj *p)
{
    Owner *owner = p->owner;
    owner->flags |= 0x20;
    func_00351324(p, func_003343EC(owner, p->f34));
    p->state.first = D_0070E640.first;
    p->state.second = D_0070E640.second;
    return func_00351218(p);
}
