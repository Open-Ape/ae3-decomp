#include "common.h"

typedef struct {
    u8 pad[8];
    s32 count;
    u8 padC[0xB0 - 0xC];
    s32 first;
    u8 padB4[0x100 - 0xB4];
    u8 flags[1];
} Object;

void func_0052C7E4(Object *self)
{
    s32 i;
    for (i = 0; i < self->count; i++) {
        if (self->flags[i]) {
            self->first = i;
            return;
        }
    }
}
