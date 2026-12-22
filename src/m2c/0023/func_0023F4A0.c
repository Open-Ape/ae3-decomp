#include "common.h"

extern s8 D_0073B9B8;
extern void *D_0073B9C0;

void **func_0023F4A0(void) {
    if (D_0073B9B8 == 0) {
        func_0023F45C(&D_0073B9C0);
        D_0073B9B8 = 1;
    }
    return &D_0073B9C0;
}
