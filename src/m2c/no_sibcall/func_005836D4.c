#include "common.h"

void func_00351358(void *);

extern u8 D_006B1BC0[];

typedef struct {
    u8 pad[0x850];
    u8 busy;
} Owner;

typedef struct {
    u8 pad[4];
    Owner *owner;
    u8 pad8[0xC0];
    u8 closed;
} Link;

typedef struct {
    void *vtable;
    u8 pad[0x28];
    Link *link;
} Object;

void func_005836D4(Object *self)
{
    self->link->closed = 1;
    self->vtable = D_006B1BC0;
    self->link->owner->busy = 0;
    func_00351358(self);
}
