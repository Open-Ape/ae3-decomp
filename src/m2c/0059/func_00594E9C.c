#include "common.h"

int func_00594E9C(int **p, int x, int a, int b, int *out)
{
    int i;
    if (x)
        for (i = 0; i < 2; i++)
            if (x == p[14][15 + i]) {
                *out = 0;
                return 1;
            }
    return 0;
}
