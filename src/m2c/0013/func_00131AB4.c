#include "common.h"

/* The bound comes from offset 0xC of the global table. */
typedef struct { s32 pad[3]; s32 count; } Table;
extern Table *D_006A59F8;

s32 func_00131AB4(s8 **self)
{
    s32 i = 0;
    s32 result;
    for (;;) {
        if (i >= D_006A59F8->count) {
            result = 1;
            /* matching device: keep the success value before the shared return. */
            asm("" : "+r"(result));
done:
            return result;
        }
        if (self[3][i++]) {
            result = 0;
            goto done;
        }
        /* matching device: preserve the separate back edge on an empty slot. */
        asm("");
    }
}
