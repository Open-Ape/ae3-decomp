#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 pad[0x2C - 0xC];
} SdEntry;

extern SdEntry D_00746218[64];

s32 sdpr2_findFreeSlot(void)
{
    s32 i;
    for (i = 0; i < 64; i++) {
        if (D_00746218[i].f4 == -1 && D_00746218[i].f8 == -1)
            break;
    }
    return i == 64 ? -1 : i;
}
