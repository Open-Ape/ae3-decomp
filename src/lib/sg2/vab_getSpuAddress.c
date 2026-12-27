#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 rest[6]; } S44;
extern S44 D_0074F840[];

s32 vab_getSpuAddress(s32 arg0, s32 *arg1, s32 *arg2) {
    S44 *p = &D_0074F840[arg0];
    *arg1 = p->fC;
    *arg2 = p->f0;
    return 0;
}
