#include "common.h"

s32 DIntr(void);
s32 EIntr(void);
s32 func_001024CC(void *);

s32 free(void *p) {
    s32 intr = DIntr();
    func_001024CC(p);
    if (intr) {
        EIntr();
    }
}
