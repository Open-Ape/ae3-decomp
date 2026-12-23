#include "common.h"
extern u8 D_0072D418[];
void func_0036D5A8(void *p);
extern u8 D_00731270[];
s32 func_0015D94C(void *, s32);



s32 func_0015C19C(void *self, s32 index)
{
    s32 result = func_0015D94C(D_00731270, index);
    /* matching device: keep the call before the epilogue in this existing folder. */
    __asm__("" : "+r"(result));
    return result;
}
