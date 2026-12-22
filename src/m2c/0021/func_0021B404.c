#include "common.h"

s32 func_0021D884();            /* static */

typedef struct T21B { u16 unk0; u16 count; u16 arr[1]; } T21B;
typedef struct O21B { void *unk0; u8 pad[0x2C]; T21B *tbl; } O21B;
s32 func_0021B404(O21B *arg0, s32 arg1) {
    T21B *t = arg0->tbl;
    if (arg1 < t->count) {
        return func_0021D884(arg0->unk0, *(u16 *)((u8 *)t + (arg1 << 1) + 4));
    }
    return 0;
}
