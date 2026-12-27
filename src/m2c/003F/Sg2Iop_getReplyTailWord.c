#include "common.h"

s32 DIntr(void);
void EIntr(void);
extern s32 D_0074B080[];

/* Returns one of the last words of the IOP reply; their meaning is open and nothing calls this. */
s32 Sg2Iop_getReplyTailWord(s32 index) {
    s32 disabled = DIntr();
    s32 value = D_0074B080[index + 98];
    if (disabled) EIntr();
    return value;
}
