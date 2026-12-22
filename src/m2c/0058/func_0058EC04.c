#include "common.h"
#include "m2c_macros.h"

void func_0058EC04(s32 arg0) {
    s32 i;
    s32 j;
    void **p;

    i = 2;
    do {
        j = i - 1;
        p = (void **)(j * 4 + arg0);
        if (*p != NULL) {
            M2C_FIELD(*(void **)*p, void (**)(void *), 4)(*p);
            *p = NULL;
        }
        i = j;
    } while (i != 0);
}
