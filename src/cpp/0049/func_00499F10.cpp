#include "common.h"

/* The lookup uses a 33-byte stride and reads its last byte as signed. */
struct Entry { u8 pad[32]; s8 value; };
struct Selection { s32 x0, x4, mode, xC, a, b; };

extern "C" {
extern Entry D_00633458[];
extern Entry D_00633648[];
extern Entry D_00633838[];
extern void *D_006A5AAC;
s32 func_0012FF24(void *, s32);

s32 func_00499F10(Selection *self)
{
    s8 r = 0;
    switch (self->mode) {
    case 0:
        r = D_00633458[self->b + self->a].value;
        break;
    case 1:
        r = D_00633458[self->b + self->a].value;
        break;
    case 2:
        r = D_00633648[self->b + self->a].value;
        break;
    case 3: {
        u8 locked = func_0012FF24(D_006A5AAC, 0x14) ^ 1;
        s32 b = self->b, a = self->a;
        if (b + a >= 25 && (locked & 1))
            break;
        /* matching device: keep the index addition separate from the bounds test. */
        asm("" : "+r"(b));
        r = D_00633838[b + a].value;
        break;
    }
    }
    return r;
}
}
