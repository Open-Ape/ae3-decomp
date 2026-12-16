#include "common.h"

typedef struct { u8 pad[0x10]; u16 flags; } Header;
typedef struct { u32 v[4]; } Vector;
typedef void (*Blend)(Vector *, Vector *, s32, f32);

extern Blend D_00720268[];
void func_003ABDB8(void *, u8 *, u8 *, Header *, u32);

static inline Vector *scale(Vector *out)
{
    return out + 2;
}

void func_003ABE60(u8 *input, Header *h, Vector *out, u32 flags, f32 t)
{
    Vector tmp[9];

    func_003ABDB8(out, (u8 *)tmp, input, h, flags);
    D_00720268[flags & 0xF](out, tmp, 0, t);
    D_00720268[(flags & 0xF0) >> 4](out + 1, tmp, 1, t);
    if (h->flags & 2) {
        scale(out)->v[0] = 0x3F800000;
        scale(out)->v[1] = 0x3F800000;
        scale(out)->v[2] = 0x3F800000;
        scale(out)->v[3] = 0x3F800000;
    } else {
        D_00720268[(flags & 0xF00) >> 8](scale(out), tmp, 2, t);
    }
}
