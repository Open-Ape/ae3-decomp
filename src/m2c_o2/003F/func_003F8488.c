#include "common.h"

typedef struct {
    u8 buf[0x200];
    s32 idx;
} Sg2Fifo;

extern s32 func_00403808(s32 id);
extern u8 *func_00403410(s32 id);
extern s32 DIntr(void);
extern s32 EIntr(void);

void func_003F8488(s32 id, u8 c)
{
    u8 *p;
    Sg2Fifo *f;
    s32 r;
    s32 i;

    if (func_00403808(id)) {
        p = func_00403410(id);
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
