/* matching device: -fno-cse-skip-blocks preserves the retail instruction order. */
#include "common.h"
#include "m2c_macros.h"

/* Runs the current order and starts the next one when it is done; answers 1 once all rounds are finished, and a
 * negative limit repeats forever. */
s32 OrderSequence_run(void *self, s32 flags) {
    M2C_UNK (***task)(M2C_UNK, s32);
    void (***nextTask)(void *, s32);
    s32 limit;
    s32 repeatLimit;
    s32 next;
    s32 result;
    void *current;
    void *following;
    void *first;

    limit = M2C_FIELD(self, s32 *, 0x44);
    if ((limit < 0) || (result = 1, ((M2C_FIELD(self, s32 *, 0xCC) < limit) != 0))) {
        task = M2C_FIELD(M2C_FIELD(self, void **, 0xC8), M2C_UNK (****)(M2C_UNK, s32), 0);
        if (M2C_FIELD(*task, s32 (**)(M2C_UNK (***)(M2C_UNK, s32), s32), 4)(task, flags) & 0xFF) {
            current = M2C_FIELD(self, void **, 0xC8);
            following = current + 4;
            M2C_FIELD(self, void **, 0xC8) = following;
            if ((following == (self + 0xC8)) || (M2C_FIELD(current, s32 *, 4) == 0)) {
                repeatLimit = M2C_FIELD(self, s32 *, 0x44);
                first = self + 0x48;
                if (repeatLimit >= 0) {
                    /* matching device: constrain the lifetime of self. */
                    __asm__("" : "+r"(self));
                    next = M2C_FIELD(self, s32 *, 0xCC) + 1;
                    M2C_FIELD(self, s32 *, 0xCC) = next;
                    result = 1;
                    if (next < repeatLimit) {
                        first = self + 0x48;
                        goto restart;
                    }
                } else {
restart:
                    M2C_FIELD(self, void **, 0xC8) = first;
                    goto advance;
                }
            } else {
advance:
                nextTask = M2C_FIELD(M2C_FIELD(self, void **, 0xC8), void (****)(void *, s32), 0);
                (**nextTask)(nextTask, flags);
                result = M2C_FIELD(M2C_FIELD(self, void **, 0), s32 (**)(void *, s32), 4)(self, flags) & 0xFF;
            }
        } else {
            result = 0;
        }
    }
    return result;
}
