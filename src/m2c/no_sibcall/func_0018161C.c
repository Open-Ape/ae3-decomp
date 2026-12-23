#include "common.h"

void func_001815B8(s32 *);

/* Only the counter is read; the callers pass five more values. */
void func_0018161C(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, u8 arg5) {
    *arg0 -= 1;
    func_001815B8(arg0);
}
