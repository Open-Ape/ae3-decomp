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
s32 EIntr(void);
s32 sh_collectClass(void *);
s32 sh_next_class(void);
s32 sh_iterator(void);
s32 sh_isValid(s32);
SgTrack *sh_getPointer(s32);
s32 Sg2Mod_isActive(s32);
void scePrintf(const char *);
s32 Sg2Sep_stopAtOnce(s32);
s32 Sg2Sep_free(s32);
s32 Sg2Sep_isEventDue(s32);
u64 Sg2Sep_readVariableLength(s32);
s32 Sg2Mod_queueBytes(s32, s32, void *);

extern u8 D_0072C4C0[];
extern char D_00727828[];
extern u8 D_0074B500[];
extern u8 D_0074B600[];
extern void (*Sg2Sep_EventHandlers[])(s32);

s32 D_0072C4B8;
s32 D_0072C638;
s32 D_0072C63C;
s32 D_0072C640;

void Sg2Sep_update(void) {
    s32 old = DIntr();
    s32 it;
    SgTrack *t;
    s32 i;

    D_0072C4B8++;
    sh_collectClass(D_0072C4C0);
    while (sh_isValid(sh_next_class())) {
        it = sh_iterator();
        t = sh_getPointer(it);
        if (t->state != 2) {
            continue;
        }
        if (D_0072C4B8 < 5) {
            t->frames++;
        }
        if (!Sg2Mod_isActive(t->slot)) {
            Sg2Sep_free(it);
        } else if (t->done == 0 && t->mode == 1 && t->frames >= 31) {
            t->done = t->mode;
            scePrintf(D_00727828);
            Sg2Sep_stopAtOnce(it);
            Sg2Sep_free(it);
        }
    }

    D_0072C640 = 0;
    sh_collectClass(D_0072C4C0);
    while (sh_isValid(sh_next_class())) {
        it = sh_iterator();
        t = sh_getPointer(it);
        if (t->state != 1) {
            continue;
        }
        D_0072C638 = 0;
        D_0072C63C = 0;
        t->time += t->step;
        while (Sg2Sep_isEventDue(it)) {
            u8 *pc = t->pc;
            u8 c = *pc;
            if ((s8)c < 0) {
                t->cmd = c;
                t->pc = pc + 1;
            }
            Sg2Sep_EventHandlers[t->cmd >> 4](it);
            if (t->state == 2) {
                break;
            }
            if (!t->skip) {
                if (sh_isValid(it)) {
                    SgTrack *u = sh_getPointer(it);
                    u->wait = Sg2Sep_readVariableLength(it);
                    u->time = 0.0f;
                }
            } else {
                t->skip = 0;
            }
        }
        if (D_0072C638) {
            Sg2Mod_queueBytes(t->slot, D_0072C638, D_0074B500);
        }
    }

    if (D_0072C640) {
        for (i = 0; i < D_0072C640; i += D_0074B600[i + 1] + 2) {
            Sg2Mod_queueBytes(D_0074B600[i], D_0074B600[i + 1], &D_0074B600[i + 2]);
        }
        D_0072C640 = 0;
    }
    if (old) {
        EIntr();
    }
}
