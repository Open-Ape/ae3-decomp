#include "common.h"

struct S { u8 pad[0x6D0]; f32 f6D0; u8 pad2[8]; bool b6DC; bool b6DD; };

static inline void Set(f32 &d, f32 v) { d = v; }

extern "C" s32 func_001B5638(S *p)
{
    Set(p->f6D0, p->b6DC ? 4.0f : 0.0f);
    p->b6DD = true;
    return 0;
}
