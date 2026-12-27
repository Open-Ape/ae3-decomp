#include "common.h"
#include "m2c_macros.h"

s32 DIntr();
M2C_UNK EIntr();
extern s32 (*D_0072C610)(void *, s32, s32, s32);
extern M2C_UNK (*D_00746E40)();
extern s32 D_0074B080[];

/* Returns the current envelope level of one of the 48 hardware voices; the library treats a voice below 2 as silent. */
s32 Sg2Iop_getVoiceEnvelope(s32 index) {
    s32 disabled = DIntr();
    s32 value = D_0074B080[index];
    if (disabled) EIntr();
    return value;
}
