#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 rest[6]; } S44;
extern S44 D_0074F840[];

s32 func_00402E18(s32 arg0) {
    return D_0074F840[arg0].f10;
}
