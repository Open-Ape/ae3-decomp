#include "common.h"

/* Sony eekernel.h: an interrupt handler ends with ExitHandler(), which the SDK defines as this macro. */
#define ExitHandler() __asm__ __volatile__("sync.l; ei")

s32 DIntr(void);
s32 iWakeupThread(s32 thid);

extern s32 D_00649DE0;
extern s32 D_00649DE4;

typedef struct {
    u8 pad[0x1F8];
    u8 a0, a1, a2, a3;
} Obj00284458;
extern Obj00284458 *D_0064ADF0;
extern Obj00284458 *D_00649DC0;



/* Write the four command bytes in the shared packet buffer. */
void func_00283D30(s32 a, s32 b, s32 c, s32 d) {
    Obj00284458 *o = D_00649DC0;
    o->a0 = a;
    o->a1 = b;
    o->a2 = c;
    o->a3 = d;
}
