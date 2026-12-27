#include "common.h"

typedef struct {
    u8 buf[0x200];
    s32 idx;
} Sg2Fifo;

extern s32 sh_isValid(s32 id);
extern u8 *sh_getPointer(s32 id);
extern s32 DIntr(void);
extern s32 EIntr(void);

/* Puts one byte of a MIDI message into the queue of a player. */
void Sg2Mod_queueByte(s32 id, u8 c)
{
    u8 *p;
    Sg2Fifo *f;
    s32 r;
    s32 i;

    if (sh_isValid(id)) {
        p = sh_getPointer(id);
        r = DIntr();
        f = (Sg2Fifo *)(p + 0x68);
        i = f->idx;
        f->buf[i] = c;
        f->idx = (i + 1) & 0x1FF;
        if (r) {
            EIntr();
        }
    }
}
