#include "common.h"

void func_001815B8(s32 *);

/* Only the counter is read; the callers pass four more values. */
void func_00181640(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    func_001815B8(arg0);
    __asm__(""); /* matching device: keeps the call from becoming a jump; the original returns here itself. */
}
