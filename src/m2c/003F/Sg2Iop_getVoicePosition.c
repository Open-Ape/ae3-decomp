#include "common.h"

s32 DIntr(void);
void EIntr(void);
extern s32 D_0074B080[];

/* Returns the play position of one of the 48 hardware voices, as the IOP reported it with its last reply. */
s32 Sg2Iop_getVoicePosition(s32 index) {
    s32 disabled = DIntr();
    s32 value = D_0074B080[index + 48];
    if (disabled) EIntr();
    return value;
}
