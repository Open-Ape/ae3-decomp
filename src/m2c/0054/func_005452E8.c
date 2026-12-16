#include "common.h"

typedef struct {
    u128 a, b;
} Name;

typedef void (*Handler)(void);

void func_002EB344(Name *);

extern u8 D_006B04F8[];
extern u8 D_006A2E98[];
extern Handler D_00693A08[];

typedef struct {
    void *vtable;
    u8 pad[0xAC];
    s32 kind;
} Object;

void func_005452E8(Object *self)
{
    Name zero;
    zero.a = 0;
    self->vtable = D_006B04F8;
    zero.b = 0;
    func_002EB344(&zero);
    D_00693A08[self->kind]();
    self->vtable = D_006A2E98;
}
