#include "common.h"

s32 DIntr(void);
s32 EIntr(void);
s32 func_001024CC(void *);

void free(void *p) {
    s32 intr = DIntr();
    func_001024CC(p);
    if (intr) {
        EIntr();
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__("");
    }
}
