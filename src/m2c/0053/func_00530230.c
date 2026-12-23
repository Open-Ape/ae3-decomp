#include "mc_access.h"

extern s32 D_006923DC; /* number of the saved game that was used last, or -1 */

/* The saved game that the menu begins with: the one that was used last, or the newest one. */
s32 func_00530230(McAccess *self)
{
    if (!self->found) {
        return 0;
    }
    if (D_006923DC < 0) {
        u64 newest;
        /* matching device: pin the index and its initial zero */
        register s32 best asm("t4");
        s32 i;

        register s32 zero asm("t6") = 0;
        /* matching device: initialize the slot index from a register */
        __asm__("" : "+r"(zero));
        newest = 0;
        best = zero;
        /* matching device: keep the index copy */
        __asm__("" : "+r"(best));
        for (i = 0; i < MC_SLOTS; i++) {
            SaveSlot *slots = self->slots;
            u64 modified = slots[i].modified;
            if (newest < modified) {
                newest = modified;
                best = i;
            }
        }
        D_006923DC = best;
    }
    return D_006923DC;
}
