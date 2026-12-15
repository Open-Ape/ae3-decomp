#include "common.h"

void func_0048164C(void *);
void func_0048180C(void *);

typedef struct {
    u8 pad[0x58];
    s32 state;
} Object;

void func_004810E4(Object *self)
{
    switch (self->state) {
    case 0:
        break;
    case 1:
        return;
    case 2:
        func_0048164C(self);
        break;
    case 3:
        func_0048180C(self);
        break;
    }
}
