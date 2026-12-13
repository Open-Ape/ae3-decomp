#include "common.h"

void func_0024CBD8(void *);
void func_0024CB38(void *);

void func_0051A33C(void **p, u8 mode)
{
    void *a = *p;
    if (a) {
        if (mode)
            func_0024CBD8(a);
        else
            func_0024CB38(a);
    }
}
