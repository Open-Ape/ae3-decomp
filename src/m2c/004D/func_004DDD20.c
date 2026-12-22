#include "common.h"
#include "m2c_macros.h"

s32 *func_0044E280();                            /* extern */
s32 *malloc(s32);                                   /* extern */

void func_004DDD20(void ***arg0) {
    void **n;

    n = malloc(0xC);
    if (n == NULL) {
        n = func_0044E280(0xC);
    }
    *arg0 = n;
    n[0] = n;
    (*arg0)[1] = *arg0;
}
