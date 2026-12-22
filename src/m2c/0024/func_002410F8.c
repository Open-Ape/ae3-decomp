#include "common.h"

extern s8 D_0073B9C8;
extern void *D_0073B9D0;

void **func_002410F8(void) {
    if (D_0073B9C8 == 0) {
        func_002410A8(&D_0073B9D0);
        D_0073B9C8 = 1;
    }
    return &D_0073B9D0;
}
