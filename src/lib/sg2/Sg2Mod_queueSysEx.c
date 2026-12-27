#include "common.h"

typedef struct {
    u8 buf[0x200];
    s32 idx;
} Sg2Fifo;

extern s32 sh_isValid(s32 id);
extern s32 sh_getPointer(s32 id);
extern s32 DIntr(void);
extern s32 EIntr(void);

void Sg2Mod_queueSysEx(s32 id, const u8 *bytes)
{
    u8 *p;
    Sg2Fifo *f;
    s32 r;
    s32 i;
    s32 end;

    if (sh_isValid(id)) {
        p = (u8 *)sh_getPointer(id);
        r = DIntr();
        f = (Sg2Fifo *)(p + 0x68);
        end = 0xF7;
        do {
            i = f->idx;
            f->buf[i] = *bytes;
            f->idx = (i + 1) & 0x1FF;
        } while (end != *bytes++);
        if (r) {
            EIntr();
        }
    }
}
