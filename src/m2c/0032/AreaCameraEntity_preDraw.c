#include "common.h"

extern void *D_00697060[2];
extern void *D_00697064;
extern s32 D_0069706C;
extern u8 D_00635548;
void func_0028572C(s32, s128, s32, s128, s32, s32);

static inline void **end_address(void)
{
    return &D_00697060[1];
}

void AreaCameraEntity_preDraw(s32 arg)
{
    /* matching device: preserve the aligned iterator slot across the call. */
    u8 saved[16] __attribute__((aligned(16)));
    /* matching device: hold the initial iterator in t7 before the loop. */
    register void *p asm("t7");
    *(void **)saved = D_00697060[0];
    if (D_00697060[0] != *end_address()) {
        p = D_00697060[0];
        asm("" : "+r"(p));
        do {
            s128 first = *(s128 *)(p + 0x90);
            /* matching device: stage the second packed argument in a3. */
            register s128 second asm("a3") = *(s128 *)(p + 0xA0);
            s32 flags = *(s32 *)(p + 0xF4);
            s32 on = 1;
            func_0028572C(on, first, (s32)(p + 0xB0), second, arg, flags);
            p = *(void **)saved;
            p = p + 0x100;
            *(void **)saved = p;
        } while (p != D_00697064);
    }
    if (D_00635548 == 0)
        D_0069706C = -1;
}
