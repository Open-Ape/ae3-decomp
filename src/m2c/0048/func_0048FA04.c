#include "common.h"

s32 func_00221668(void *);

typedef struct {
    u8 pad[0x4C];
    u32 mode;
    u8 pad50[0x128 - 0x50];
    u8 found;
} Object;

static inline u8 IsIdle(Object *self)
{
    return self->mode < 2;
}

void func_0048FA04(Object *self, void *item)
{
    if (IsIdle(self)) {
        if (func_00221668(item)) {
            self->found = 1;
        }
    }
}

