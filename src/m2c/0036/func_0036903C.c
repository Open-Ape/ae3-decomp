#include "common.h"

s32 func_0036900C(void *);

typedef struct {
    u8 pad[0x30];
    s32 flags;
} Inner;

s32 func_0036903C(Inner **self)
{
    if (func_0036900C(self) != 0) {
        return ((*self)->flags ^ 1) & 1;
    }
    return 0;
}

