#include "common.h"

typedef struct {
    u8 pad[0x40];
    s32 unk40;
} Owner_33FA68;

typedef struct {
    s32 unk0;
    Owner_33FA68 *owner;
} S_33FA68;

s32 func_003447B0(s32 arg0);
u8 func_00344BF0(s32 arg0, s32 arg1);

u8 func_0033FA68(S_33FA68 *self, s32 arg1)
{
    s32 index = func_003447B0(arg1);

    return func_00344BF0(self->owner->unk40, index);
}
