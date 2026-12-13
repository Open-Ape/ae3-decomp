#include "common.h"

typedef void (*PowerCallback)(void *);
extern PowerCallback powerCallback __asm__("D_00745F88");
extern void *callbackGp __asm__("D_00745F8C");
extern void *callbackArg __asm__("D_00745F90");
extern int configuring __asm__("D_0069A524");

void _sceCd_Poff_Intr(void)
{
    PowerCallback target = powerCallback;
    if (target && !configuring) {
        void *savedGp;
        __asm__ volatile("move %0,$gp\n\tlw $gp,%1" : "=&r"(savedGp) : "m"(callbackGp));
        target(callbackArg);
        __asm__ volatile("move $gp,%0" : : "r"(savedGp));
    }
}
