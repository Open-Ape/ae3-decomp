#include "common.h"

int func_00477624(int **p)
{
    int i;
    p += 73;
    for (i = 0; i < 9; i++)
        if ((*p++)[22] == 2)
            return 0;
    return 1;
}
