/* newlib PS2 port: __malloc_lock. Disables interrupts on the first nested lock (unless called from an interrupt
   handler) and counts the nesting depth. */
#include "common.h"

extern s32 D_006A1768; /* lock depth */
extern s32 D_006A176C; /* interrupt state returned by DIntr */

s32 QueryIntrContext(void);
s32 DIntr(void);

void __malloc_lock(void *r) {
    if (QueryIntrContext() == 1) {
        return;
    }
    if (D_006A1768 == 0) {
        D_006A176C = DIntr();
    }
    D_006A1768++;
}
