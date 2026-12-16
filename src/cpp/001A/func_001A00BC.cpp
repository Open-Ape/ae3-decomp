#include "common.h"

struct Motion { s32 (**vt)(Motion *); };

struct Actor {
    u8 pad[0x3BC];
    u8 flag;
    u8 pad3BD[0x64C - 0x3BD];
    Motion *motion;
    u8 pad650[0x6C0 - 0x650];
    s128 pos;
};

extern "C" s128 func_0019EDF4(Actor *);

extern "C" s32 func_001A00BC(Actor *self)
{
    Motion *m = self->motion;
    /* matching device: reload the receiver for the virtual call. */
    __asm__("" : "+r"(m));
    if (m->vt[2](self->motion) == 1)
        self->pos = func_0019EDF4(self);
    else
        self->flag = 0;
    return 0;
}
