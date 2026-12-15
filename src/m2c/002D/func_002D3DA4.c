#include "common.h"

typedef struct {
    u8 pad0[0xE0];
    s16 unkE0;
    u8 pad1[0x2];
    s32 unkE4;
    u8 pad2[0x18];
    s32 unk100;
} S_002D3DA4;

extern S_002D3DA4 *D_00693CDC;

void func_0026CD6C(f32);

void func_002D3DA4(void)
{
    D_00693CDC->unkE4 = 0;
    D_00693CDC->unkE0 = 0;
    D_00693CDC->unk100 = 0;
    func_0026CD6C(0.3f);
}
