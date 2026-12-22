#include "common.h"

/* Sony eekernel.h: an interrupt handler ends with ExitHandler(), which the SDK defines as this macro. */
#define ExitHandler() __asm__ __volatile__("sync.l; ei")

s32 DIntr(void);
s32 iWakeupThread(s32 thid);

extern s32 D_00649DE0;
extern s32 D_00649DE4;

typedef struct {
    u8 pad[0xA0];
    u8 a0, a1, a2, a3;
} Obj00284458;
extern Obj00284458 *D_0064ADF0;

/* Interrupt handler (cause 5): wake the waiting thread, or count the event and acknowledge it */
s32 func_002843D4(s32 cause) {
    u32 stat;

    DIntr();
    if (cause == 5) {
        stat = *(volatile u32 *)0x10003C30;
        if (stat & 0x4000) {
            iWakeupThread(D_00649DE0);
        } else if (stat == 0x2000) {
            D_00649DE4++;
            *(volatile u32 *)0x10003C10 = 8;
        }
    }
    ExitHandler();
    return 0;
}

/* The function after func_002843D4 (0x00284458). Nothing calls it directly. */
void func_00284458(s32 a, s32 b, s32 c, s32 d) {
    Obj00284458 *o = D_0064ADF0;
    o->a0 = a;
    o->a1 = b;
    o->a2 = c;
    o->a3 = d;
}
