#include "common.h"

typedef struct { u8 pad[0x64]; void *f64[2]; } G;
extern G D_00742C48;
void func_0035DC24(void *);

void func_0035E6F0(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (D_00742C48.f64[i] != NULL) {
            func_0035DC24(D_00742C48.f64[i]);
        }
    }
}
