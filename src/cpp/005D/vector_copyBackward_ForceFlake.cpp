// std_copyBackward_Octaword: std::__copy_backward(first, last, result, random_access_iterator_tag) for a 32-byte element of two
// 128-bit words (GCC 3.2 libstdc++ shape), out of line.
#include "common.h"
typedef int ptrdiff_t;

struct T {
    u128 a, b;
};
struct random_access_iterator_tag {};



extern "C" T *vector_copyBackward_ForceFlake(T *__first, T *__last, T *__result, random_access_iterator_tag)
{
    for (ptrdiff_t __n = __last - __first; __n > 0; --__n)
        *--__result = *--__last;
    return __result;
}
