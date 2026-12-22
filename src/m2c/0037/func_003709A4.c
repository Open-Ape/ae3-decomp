#include "common.h"

/* matching device: the performance counter registers have no C form. */
#define SYNCP() __asm__ volatile("sync.p")

/* Stops the two performance counters, clears them and starts them again with the control value of the profiler. */
void func_003709A4(void)
{
    __asm__ volatile("mtps $0, 0");
    SYNCP();
    __asm__ volatile("mtpc $0, 0");
    SYNCP();
    __asm__ volatile("mtpc $0, 1");
    SYNCP();
    __asm__ volatile("mtps %0, 0" : : "r"(0x8003783E));
    SYNCP();
}
