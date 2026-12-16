/* matching device: -fno-schedule-insns for instruction scheduling and register allocation. */
#include "common.h"

typedef struct {
    u128 *data;
    u32 count;
} Buf;

char *func_003A72D8(void *p);

s32 func_003AED00(u8 *o) {
    Buf *b = *(Buf **)func_003A72D8(o + 0x10);
    u32 n = b->count;
    u128 *p = b->data;
    u32 i;

    for (i = 0; i < n; i++) {
        p[i] = 0;
    }
    return 0;
}
