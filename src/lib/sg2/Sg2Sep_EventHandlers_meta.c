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

s32 sh_isValid(s32);
s32 sh_getPointer(s32);
extern u8 D_0074B500[];
s32 D_0072C638;
s32 D_0072C63C;

void Sg2Sep_EventHandlers_meta(s32 id)
{
    if (sh_isValid(id)) {
        SgTrack *t = (SgTrack *)sh_getPointer(id);
        s32 cmd = t->cmd;
        if (cmd == 0xFF) {
            s32 a = *t->pc++;
            u8 b = *t->pc++;
            if (a == 0x2F) {
                t->pc = 0;
                t->state = 2;
                a = 0x3F;
                if (D_0072C63C != cmd) {
                    D_0072C63C = cmd;
                    D_0074B500[D_0072C638++] = cmd;
                }
                D_0074B500[D_0072C638++] = a;
                D_0074B500[D_0072C638++] = b;
            }
        }
    }
}
