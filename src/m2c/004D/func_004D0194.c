#include "common.h"

typedef struct { u8 pad[0x18]; s32 *cur; s32 *beg; } D194;
void func_004CFD68(D194 *);

void func_004D0194(D194 *arg0) {
    if (arg0->cur != arg0->beg) {
        arg0->cur--;
    } else {
        func_004CFD68(arg0);
    }
}
