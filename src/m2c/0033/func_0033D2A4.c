#include "common.h"
#include "m2c_macros.h"

s32 func_00221668(s32);
s32 func_003391EC(void);

s32 func_0033D2A4(void *self, s32 actor)
{
    _Bool blocked = M2C_FIELD(self, s32 *, 0x830) > 0
        || (M2C_FIELD(self, s32 *, 0x48C) & 0x100)
        || M2C_FIELD(self, s32 *, 0x7D0) > 0
        || func_00221668(actor) != 0
        || (func_003391EC() != 0 && actor == func_003391EC())
        || M2C_FIELD(self, u8 *, 0x47D) != 0
        || (M2C_FIELD(self, s32 *, 0x840) ^ 15) == 0;
    return !blocked;
}
