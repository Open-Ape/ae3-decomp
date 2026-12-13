#include "common.h"

int func_003723B0(int ***p)
{
    int **v = *p;
    return v[1] - v[0] ? v[0][0] : 0;
}
