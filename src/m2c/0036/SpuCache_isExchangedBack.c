#include "common.h"

s32 SpuCache_isIdle(void *);

typedef struct {
    u8 pad[0x30];
    s32 flags;
} Inner;

/* Tells whether the cache rests and both memories hold their original contents, because the number of finished
 * exchanges is even. */
s32 SpuCache_isExchangedBack(Inner **self)
{
    if (SpuCache_isIdle(self) != 0) {
        return ((*self)->flags ^ 1) & 1;
    }
    return 0;
}

