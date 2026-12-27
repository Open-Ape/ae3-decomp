#include "common.h"

void std_pad_char();

/* Pads a text or numeric field to the requested width using the stream's alignment and fill character. */
void std_pad_char_S_pad(s32 arg0, s8 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u8 arg6) {
    std_pad_char(arg0, arg1, arg2, arg3, arg4, arg5, arg6);
    return;
}
