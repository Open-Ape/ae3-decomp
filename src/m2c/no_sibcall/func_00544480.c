#include "common.h"

void func_0027242C(s32, void *);

extern u8 D_006B0488[];
extern s32 D_00649D60;

typedef struct {
    void *vtable;
    void *sender;
} Message;

typedef struct {
    u8 pad[0x140];
    s32 f140, f144;
} Object;

void func_00544480(Object *self)
{
    Message m;
    s32 i = 15;
    while (i--) {
    }
    m.sender = self;
    m.vtable = D_006B0488;
    self->f144 = 0;
    self->f140 = 0;

    func_0027242C(D_00649D60, &m);
}

