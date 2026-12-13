#include "common.h"

#define REG32(addr) (*(volatile u32 *)(addr))
#define IPU_CONTROL REG32(0x10002010)
#define IPU_COMMAND REG32(0x10002000)
#define IPU_INPUT_FIFO (*(volatile u128 *)0x10007010)

extern const volatile u128 quantizationMatrix[] __asm__("D_0069E550");
extern const volatile u128 vectorQuantizationTable[] __asm__("D_0069E5A0");
int DIntr(void);
int enableInterrupts(void) __asm__("func_0043FBF0");

void func_004128A8(u32 control)
{
    int enabled = DIntr();
    REG32(0x1000f590) = REG32(0x1000f520) | 0x10000;
    REG32(0x1000b400) = control;
    REG32(0x1000f590) = REG32(0x1000f520) & ~0x10000;
    if (enabled)
        enableInterrupts();
}

static inline void waitForIpu(void)
{
    int status;
    do {
        status = IPU_CONTROL;
        __asm__ volatile("nop");
    } while (status < 0);
}

void sceIpuInit(void)
{
    func_004128A8(1);
    IPU_CONTROL = 0x40000000;
    waitForIpu();
    IPU_COMMAND = 0;
    waitForIpu();

    IPU_INPUT_FIFO = quantizationMatrix[0];
    IPU_INPUT_FIFO = quantizationMatrix[1];
    IPU_INPUT_FIFO = quantizationMatrix[2];
    IPU_INPUT_FIFO = quantizationMatrix[3];
    IPU_INPUT_FIFO = quantizationMatrix[4];
    IPU_INPUT_FIFO = quantizationMatrix[4];
    IPU_INPUT_FIFO = quantizationMatrix[4];
    IPU_INPUT_FIFO = quantizationMatrix[4];
    IPU_COMMAND = 0x50000000;
    waitForIpu();
    IPU_COMMAND = 0x58000000;
    waitForIpu();

    IPU_INPUT_FIFO = vectorQuantizationTable[0];
    IPU_INPUT_FIFO = vectorQuantizationTable[1];
    IPU_COMMAND = 0x60000000;
    waitForIpu();
    IPU_COMMAND = 0x90000000;
    waitForIpu();
    IPU_CONTROL = 0x40000000;
    waitForIpu();
    IPU_COMMAND = 0;
    waitForIpu();
}
