#include "common.h"

typedef struct {
    s32 id;
    s32 pad[3];
} Entry_0028A7E8;

typedef struct {
    Entry_0028A7E8 *entries;
} Table_0028A7E8;

extern s32 func_00521690(void *, const char *, s32);

void func_0028A7E8(Table_0028A7E8 **pt, s32 i, s32 arg2) {
    if (i >= 0) {
        Table_0028A7E8 *t = *pt;
        func_00521690(t, *(s32 *)((u8 *)t->entries + (i << 4)), arg2);
    }
}
