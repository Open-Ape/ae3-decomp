#include "common.h"

typedef struct {
    s32 state;      /* 0x00 */
    u8 pad04[0xC];
    s32 slot;       /* 0x10 */
    u8 pad14[0x8];
    f32 step;       /* 0x1C */
    f32 time;       /* 0x20 */
    f32 wait;       /* 0x24 */
    u8 pad28[0x8];
    u8 *pc;         /* 0x30 */
    u8 skip;        /* 0x34 */
    s32 cmd;        /* 0x38 */
    s32 frames;     /* 0x3C */
    s32 mode;       /* 0x40 */
    s32 done;       /* 0x44 */
} SgTrack;

s32 DIntr(void);
s32 func_0043FBF0(void);
s32 func_00403118(void *);
s32 sh_next_class(void);
s32 sh_iterator(void);
s32 func_00403808(s32);
SgTrack *func_00403410(s32);
s32 func_003F90D0(s32);
s32 func_004387C8(const char *);
s32 func_003FC6F8(s32);
s32 func_003FC268(s32);
s32 func_003FD380(s32);
u64 func_003FD318(s32);
s32 slot_on_se(s32, s32, void *);

extern u8 D_0072C4C0[];
extern char D_00727828[];
extern u8 D_0074B500[];
extern u8 D_0074B600[];
extern void (*D_0069E1A0[])(s32);

s32 D_0072C4B8;
s32 D_0072C638;
s32 D_0072C63C;
s32 D_0072C640;

void func_003FCE80(void) {
    s32 old = DIntr();
    s32 it;
    SgTrack *t;
    s32 i;

    D_0072C4B8++;
    func_00403118(D_0072C4C0);
    while (func_00403808(sh_next_class())) {
        it = sh_iterator();
        t = func_00403410(it);
        if (t->state != 2) {
            continue;
        }
        if (D_0072C4B8 < 5) {
            t->frames++;
        }
        if (!func_003F90D0(t->slot)) {
            func_003FC268(it);
        } else if (t->done == 0 && t->mode == 1 && t->frames >= 31) {
            t->done = t->mode;
            func_004387C8(D_00727828);
            func_003FC6F8(it);
            func_003FC268(it);
        }
    }

    D_0072C640 = 0;
    func_00403118(D_0072C4C0);
    while (func_00403808(sh_next_class())) {
        it = sh_iterator();
        t = func_00403410(it);
        if (t->state != 1) {
            continue;
        }
        D_0072C638 = 0;
        D_0072C63C = 0;
        t->time += t->step;
        while (func_003FD380(it)) {
            u8 *pc = t->pc;
            u8 c = *pc;
            if ((s8)c < 0) {
                t->cmd = c;
                t->pc = pc + 1;
            }
            D_0069E1A0[t->cmd >> 4](it);
            if (t->state == 2) {
                break;
            }
            if (!t->skip) {
                if (func_00403808(it)) {
                    SgTrack *u = func_00403410(it);
                    u->wait = func_003FD318(it);
                    u->time = 0.0f;
                }
            } else {
                t->skip = 0;
            }
        }
        if (D_0072C638) {
            slot_on_se(t->slot, D_0072C638, D_0074B500);
        }
    }

    if (D_0072C640) {
        for (i = 0; i < D_0072C640; i += D_0074B600[i + 1] + 2) {
            slot_on_se(D_0074B600[i], D_0074B600[i + 1], &D_0074B600[i + 2]);
        }
        D_0072C640 = 0;
    }
    if (old) {
        func_0043FBF0();
    }
}
