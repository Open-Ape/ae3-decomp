#include "common.h"

struct Pair { int a, b; };
struct Owner {
    u8 pad[0x10];
    u8 data[0x230];
    float f240, f244, f248, f24C, f250, f254;
};
struct Context {
    u8 pad[0x20];
    Owner *owner;
    u8 gap[8];
    Pair action;
};
extern "C" {
extern const Pair D_00710790;
void func_003555C4(void *);
void func_00345520(Owner *, float);
int func_00351218(Context *);
}

extern "C" int func_005A8A00(Context *self)
{
    Owner *owner = self->owner;
    float zero = 0.0f;
    owner->f24C = zero;
    owner->f254 = zero;
    owner->f250 = zero;
    owner->f244 = zero;
    owner->f240 = zero;
    func_003555C4(owner->data);
    func_00345520(owner, -117.0f);
    const Pair *p = &D_00710790;
    int first = p->a;
    int second = p->b;
    self->action.a = first;
    self->action.b = second;
    return func_00351218(self);
}
