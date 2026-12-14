#include "common.h"

void func_003328CC(void *, s32);

typedef struct Object Object;
typedef struct {
    u8 pad[0x1C];
    void (*update)(Object *);
} Vtbl;

typedef struct {
    u8 pad[0x43C];
    u8 linked;
} Owner;

struct Object {
    Vtbl *vt;
    u8 pad[0x68];
    Owner *owner;
    u8 pad70[4];
    u8 f74;
    u8 f75;
};

void func_00332800(Object *self)
{
    self->f75 = 0;
    self->f74 = 1;
    if (self->owner->linked) {
        func_003328CC(self, 1);
    }
    self->vt->update(self);
}
