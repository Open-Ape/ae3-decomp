#include "common.h"

int func_001815AC(void);
void func_00607034(void *, int);

void func_00606A04(void *p) {
    if (*(u8 *)(p + 0xD7) && !func_001815AC()) {
        if (*(int *)(p + 0xDC) > 0) {
            func_00607034(p, *(int *)(p + 0xD8));
            --*(int *)(p + 0xDC);
        } else {
            void *obj = *(void **)(p + 0x14) + 0x5F0;
            (**(void (***)(void *, int))obj)(obj, 1);
        }
    }
}
