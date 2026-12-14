#include "common.h"

typedef struct {
    u8 pad[0x1C];
    void *unk1C;
} S_27718C;

u8 func_0026B06C(void *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

u8 func_0027718C(S_27718C *self, s32 arg1, s32 arg2, s32 arg3)
{
    return func_0026B06C(self->unk1C, arg1, arg2, arg3, 0);
}
