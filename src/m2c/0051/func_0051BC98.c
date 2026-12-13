#include "common.h"
static inline u8 before(int *a, int *b)
{
    int d = a[69] - b[69];
    return d ? d > 0 : b < a;
}
int **func_0051BC98(int **a, int **b, int **c)
{
    if (before(*a, *b)) {
        if (before(*b, *c))
            return b;
        return before(*a, *c) ? c : a;
    }
    if (before(*a, *c))
        return a;
    return before(*b, *c) ? c : b;
}
