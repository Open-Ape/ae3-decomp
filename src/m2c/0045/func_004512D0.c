#include "common.h"
#include <stdio.h>

extern f32 D_006302B8[];
extern const char D_006BA370[];

char *func_004512D0(u8 *self, char *out) {
    sprintf(out, D_006BA370, D_006302B8[*(s32 *)(self + 0x34)]);
    return out;
}
