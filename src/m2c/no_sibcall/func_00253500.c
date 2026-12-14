#include "common.h"

typedef struct {
    u8 pad[4];
    void *target;
} Entry;

typedef struct {
    u8 pad[0x14];
    Entry **entries;
} Table;

s32 func_00252F2C(void *, s32, s32);

s32 func_00253500(Table **self, s32 i, s32 a, s32 b) {
    return func_00252F2C((*self)->entries[i]->target, a, b);
}
