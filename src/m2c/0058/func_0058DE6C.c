#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                  /* extern */

void func_0058DE6C(s32 arg0) {
    s32 i;
    s32 j;
    void **p;

    i = 4;
    do {
        j = i - 1;
        p = (void **)(j * 4 + arg0);
        if (*p != NULL) {
            func_0041A3B0(*p);
            *p = NULL;
        }
        i = j;
    } while (i != 0);
}
