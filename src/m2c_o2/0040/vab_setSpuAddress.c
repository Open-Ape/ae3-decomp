#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 rest[6]; } S44;
extern S44 D_0074F840[];
s32 vab_isOpen(s32 arg0);

/* Notes where in sound memory the samples of a bank were loaded; called right after the bank was opened. */
s32 vab_setSpuAddress(s32 arg0, s32 arg1) {
    S44 *e = &D_0074F840[arg0];
    if (vab_isOpen(arg0) == 0) {
        return -1;
    }
    e->fC = arg1;
    return 0;
}
