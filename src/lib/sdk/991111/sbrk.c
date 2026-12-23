#include "common.h"

extern char *D_006A1784;
extern char *EndOfHeap(void);
extern int *func_00428CA8(void);

void *sbrk(int incr)
{
    u32 stat;
    u32 s;
    char *new_end;
    char *prev;

    __asm__ volatile("mfc0 %0, $12" : "=r"(stat));
    stat &= 0x10000;
    if (stat) {
        do {
            __asm__ volatile("di");
            __asm__ volatile("sync.p");
            __asm__ volatile("mfc0 %0, $12" : "=r"(s));
        } while (s & 0x10000);
    }
    new_end = D_006A1784 + incr;
    if (EndOfHeap() < new_end) {
        *func_00428CA8() = 12;
        if (stat) {
            __asm__ volatile("ei");
        }
        return (void *)-1;
    }
    prev = D_006A1784;
    D_006A1784 = new_end;
    if (stat) {
        __asm__ volatile("ei");
    }
    return prev;
}
