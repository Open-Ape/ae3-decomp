#include "common.h"

typedef struct { int first, second; } State;
typedef struct { u8 pad[0x477]; u8 b477; } Owner;
typedef struct {
    u8 pad[0x20];
    Owner *owner;
    u8 pad24[8];
    State state;
    int f34;
    int pad38;
    int f3C;
} Obj;

const State D_00713640;
void func_003A5C34(int, int);
int func_00351218(Obj *);

int func_005B2740(Obj *p)
{
    Owner *owner = p->owner;
    func_003A5C34(p->f34, 1);
    p->f3C = 0;
    owner->b477 = 0;
    p->state.first = D_00713640.first;
    p->state.second = D_00713640.second;
    return func_00351218(p);
}
