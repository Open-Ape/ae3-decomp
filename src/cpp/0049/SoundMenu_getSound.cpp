#include "common.h"

/* The lookup uses a 33-byte stride and reads its last byte as signed. */
struct Entry { u8 pad[32]; s8 value; };
struct Selection { s32 x0, x4, mode, xC, a, b; };

extern "C" {
extern Entry D_00633458[];
extern Entry D_00633648[];
extern Entry D_00633838[];
extern void *D_006A5AAC;
s32 FilmList_isSetUnlocked(void *, s32);

/* Returns the number of the selected sound effect, or 0 for the last entries of page three as long as they are locked. */
s32 SoundMenu_getSound(Selection *self)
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
        u8 locked = FilmList_isSetUnlocked(D_006A5AAC, 0x14) ^ 1;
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
