#include "common.h"

void func_00468FC8(void *);
void func_004690B4(void *);

typedef struct {
    u8 pad[0x58];
    s32 state;
} Object;

void func_00468F80(Object *self)
{
    switch (self->state) {
    case 0:
        break;
    case 1:
        func_00468FC8(self);
        break;
    case 2:
        func_004690B4(self);
        break;
    }
}

