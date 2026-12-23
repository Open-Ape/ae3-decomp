#include "common.h"

void func_001815B8(s32 *);

/* Only the counter is read; the callers pass three more values. */
void func_001815EC(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_001815B8(arg0);
    *arg0 += 1;
}
