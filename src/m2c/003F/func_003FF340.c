#include "common.h"

typedef struct Sg2Voice { u8 pad[0xE8]; } Sg2Voice;
Sg2Voice *func_00400920(s32);
s32 func_00400900(s32);

s32 func_003FF340(s32 voice)
{
    Sg2Voice *v = func_00400920(voice);
    return func_00400900(voice) ? *(s32 *)(v->pad + 0x50) : 0;
}
