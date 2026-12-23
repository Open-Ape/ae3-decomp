#include "common.h"

/* Frees a block: blocks inside the 64 x 1 KB pool (D_007596A0) only clear their bit in the 64-bit use mask
 * (D_007696A0) with interrupts disabled; any other pointer is a heap block whose header starts 0x50 bytes before it. */
extern u8 D_007596A0[64][0x400];
extern u64 D_007696A0;
extern s32 D_00759690;
extern s32 DIntr(void);
extern s32 EIntr(void);
extern void free(void *);

void __cxa_free_exception(u8 *p) {
    if (p >= D_007596A0[0] && p < D_007596A0[64]) {
        u32 idx = (u32)(p - D_007596A0[0]) >> 10;
        s32 r = DIntr();
        D_007696A0 &= ~((u64)1 << idx);
        if ((D_00759690 = r) != 0) {
            EIntr();
            /* matching device: keep the last call from becoming a tail jump. */
            __asm__("");
        }
        return;
    }
    free(p - 0x50);
}
