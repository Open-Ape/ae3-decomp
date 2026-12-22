#include "common.h"
#include "m2c_macros.h"

void func_00584E50(s32 arg0) {
    s32 i = 6;
    s32 j;
    s32 p;
    do {
        j = i - 1;
        p = (j << 2) + arg0;
        if (*(void ***)p != NULL) {
            M2C_FIELD(**(void ***)p, void (**)(void **), 4)(*(void ***)p);
            *(void ***)p = NULL;
        }
        i = j;
    } while (i != 0);
}
