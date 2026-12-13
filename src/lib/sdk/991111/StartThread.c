#include "common.h"

typedef struct {
    s32 status;
    void *entry;
    u8 *stack;
    s32 stackSize;
    u32 otherAttributes[8];
} ThreadStatus;

int func_004365B0(void);
int DIntr(void);
int func_0043FBF0(void);
int func_004359E0(int thread, ThreadStatus *status);
int func_00435900(int thread, void *argument);

int StartThread(int thread, void *argument)
{
    ThreadStatus status;
    int result;
    u8 *context;

    if (func_004365B0() || !DIntr())
        return -1;
    result = func_004359E0(thread, &status);
    if (result < 0) {
        func_0043FBF0();
        return result;
    }
    if (status.status != 0x10) { /* THS_DORMANT */
        func_0043FBF0();
        return -1;
    }
    context = status.stack + status.stackSize - 0x2a0;

    /* Clear the saved EE register slots, set a0 and preserve the signed 32-bit
       values the kernel supplied for gp, sp, fp and ra in their 128-bit slots. */
    __asm__ volatile(
        ".irp off,0,16,32,48,64,80,96,112,128,144,160,176,192,208,224,240,"
        "256,272,288,304,320,336,352,368,384,400,416,432,512,528,544,560,576,592,608,624\n\t"
        "sq $0,\\off(%0)\n\t"
        ".endr\n\t"
        "sll $8,%1,0\n\t"
        "sd $8,64(%0)\n\t"
        ".irp off,448,464,480,496\n\t"
        "lw $8,\\off(%0)\n\t"
        "sd $8,\\off(%0)\n\t"
        "sd $0,8+\\off(%0)\n\t"
        ".endr"
        : : "r"(context), "r"(argument) : "$8", "memory");

    func_0043FBF0();
    return func_00435900(thread, argument);
}
