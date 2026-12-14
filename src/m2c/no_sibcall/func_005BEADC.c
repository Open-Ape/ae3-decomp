#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void func_0020B498(void *, Name *);
void func_00379864(void *);

extern u8 D_006B43D8[];

typedef struct {
    void *vtable;
    u8 pad[0x9C];
    u8 member[1];
} Object;

void func_005BEADC(Object *self, Name *name)
{
    Name copy = *name;
    func_0020B498(self, &copy);
    self->vtable = D_006B43D8;
    func_00379864(self->member);
}
