#include "common.h"

void func_0037A6DC(void *, f32);
extern char D_006B4298[];

typedef struct {
    u8 pad0[0x3E0];
    s128 *pose;
} Owner;

typedef struct {
    void *vt;
    Owner *owner;
    _Bool active;
    u8 pad9[7];
    s128 a0;
    s128 b0;
    s128 a1;
    s128 b1;
    s128 a2;
    s128 b2;
    u8 timer[4];
} Obj;

void func_005BAD90(Obj *self, Owner *owner)
{
    s128 *p;
    self->vt = D_006B4298;
    func_0037A6DC(self->timer, 0.0f);
    p = owner->pose;
    self->owner = owner;
    self->active = 0;
    {
        s128 a = p[0];
        s128 b;
        self->a2 = a;
        self->a1 = a;
        self->a0 = a;
        b = p[2];
        self->b2 = b;
        self->b1 = b;
        self->b0 = b;
    }
}
