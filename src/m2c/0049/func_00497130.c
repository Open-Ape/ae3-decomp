#include "common.h"

void func_00497324(void *);

typedef struct {
    u8 pad[0x58];
    s32 state;
} Object;

void func_00497130(Object *self)
{
    switch (self->state) {
    case 0:
        break;
    case 1:
        return;
    case 2:
        func_00497324(self);
        break;
    }
}
