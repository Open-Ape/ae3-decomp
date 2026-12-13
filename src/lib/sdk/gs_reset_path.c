#include "common.h"

#define VIF1_FBRST (*(volatile u32 *)0x10003C10)
#define VIF1_ERR   ((volatile u32 *)0x10003C20)
#define VIF1_FIFO  ((volatile u128 *)0x10005000)
#define GIF_CTRL   (*(volatile u32 *)0x10003000)

extern const u128 D_0069E280[];

void sceGsResetPath(void)
{
    register u32 state __asm__("$4");
    u32 reset = 1;
    register volatile u32 *error_register __asm__("$3") = VIF1_ERR;
    u32 error_mask;

    VIF1_FBRST = reset;
    /* Complete the VIF1 error-mask write before accessing the VU control register. */
    __asm__ volatile (
        ".set push\n\t"
        ".set noreorder\n\t"
        "li %0,2\n\t"
        "move %1,$0\n\t"
        "sw %0,0(%2)\n\t"
        "sync\n\t"
        "cfc2 %1,$vi28\n\t"
        ".set pop"
        : "=&r"(error_mask), "=&r"(state)
        : "r"(error_register)
        : "memory"
    );
    state |= 0x200;
    __asm__ volatile ("ctc2 %0,$vi28\n\tsync.p" :: "r"(state) : "memory");
    {
        const u128 *source = D_0069E280;
        volatile u128 *fifo = VIF1_FIFO;
        u128 first = source[0];
        u128 second;
        *fifo = first;
        second = source[1];
        *fifo = second;
    }
    GIF_CTRL = reset;
}
