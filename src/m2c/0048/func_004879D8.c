#include "common.h"

void func_001043E8(u8 *, int, int);

void func_004879D8(u8 *p)
{
    if (!*(int *)(p + 88)) {
        p[123] = 1;
        func_001043E8(p, 1, 1);
    }
}
