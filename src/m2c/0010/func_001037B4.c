#include "common.h"

typedef int v4si_1037B4 __attribute__((vector_size(16)));

extern v4si_1037B4 D_006B8120;

s32 func_001037B4(void) {
    v4si_1037B4 eq = __builtin_mips5900_pceqw(*(v4si_1037B4 *)0x01FA0000, D_006B8120);
    u64 n;
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0" : "=r"(n) : "r"(eq));
    return n != 0;
}
