#include "common.h"

typedef struct Mgr {
    u8 pad[0x64];
    void *slots[2];
} Mgr;

extern Mgr D_00742C48;
extern s32 func_0035E4E4(s32, u8);

s32 func_0035E55C(u8 arg)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (D_00742C48.slots[i] != NULL && func_0035E4E4(i, arg))
            return 1;
    }
    return 0;
}
