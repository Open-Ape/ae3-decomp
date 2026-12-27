#include "common.h"

/* Sg2 (-O2 -G0): set channel parameters, then set flag 0x80 (dirty).
   The three divides (x / 12, x % 12, (x % 12) * 4 / 3) have unused results and are deleted
   after reload, but their divide-by-zero traps remain. The first trap prints beqzl/break; the
   other two are suppressed at output (anti-dependent trap), which leaves retail's dead
   li 12 / li 3. */

s32 Sg2SlotHandle_isValid(s32);
s32 *Sg2SlotHandle_getSlot(s32);

/* Sets everything that decides the basic pitch of a voice when a note starts. */
void Sg2Slot_setNote(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 *p = Sg2SlotHandle_getSlot(arg0);
    if (Sg2SlotHandle_isValid(arg0) != 0) {
        s32 x = 0;
        s32 a, b, c;
        p[9] = arg1;
        p[11] = arg2;
        p[10] = arg3;
        p[12] = arg4;
        p[30] = arg5;
        a = x / 12;
        b = x % 12;
        c = (b * 4) / 3;
        p[0] |= 0x80;
    }
}
