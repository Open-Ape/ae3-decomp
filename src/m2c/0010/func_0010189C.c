#include "common.h"

s32 DIntr(void);
s32 EIntr(void);
s32 func_001024CC(void *);
s32 func_00102C54(void *);



void func_0010189C(void *p) {
    s32 intr = DIntr();
    func_00102C54(p);
    if (intr) {
        EIntr();
        /* matching device: keeps the last call from becoming a tail jump. */
        __asm__("");
    }
}
