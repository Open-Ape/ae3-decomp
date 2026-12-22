#include "common.h"

/* First entry of the handler table D_006A7950. The loop walks the bits of `mask` and has no body left.
   The assembler pads the two-instruction loop for the R5900 short-loop bug and puts the padding before the function
   label, so the branch goes back past the start of the function, as in retail. */
void func_0017EF00(void *self, void *owner, s32 mask) {
    while (mask != 0) {
        mask >>= 1;
    }
}
