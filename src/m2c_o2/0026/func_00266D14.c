#include "common.h"

typedef struct { s128 a, b; } Name;
extern const char D_006EC9C0[];
void Octaword_fromText(Name *, const char *);
/* The wrapper forwards the incoming float in f12. */
s32 func_00266A80(s32, s32, f32);

s32 func_00266D14(f32 f)
{
    /* matching device: reserve the leading name slot. */
    Name space;
    Name n;
    s32 r = 1;
    Octaword_fromText(&n, D_006EC9C0);
    func_00266A80((s32)&n, (s32)&r, f);
    return r == 0 ? 1 : r;
}
