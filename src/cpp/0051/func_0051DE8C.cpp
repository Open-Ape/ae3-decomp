#include "common.h"

struct T {
    u64 v[18] __attribute__((aligned(16)));
};

extern "C" T *func_0051DE8C(T *first, T *last, T *result)
{
    for (int n = last - first; n > 0; ++first, ++result, --n)
        *result = *first;
    return result;
}
