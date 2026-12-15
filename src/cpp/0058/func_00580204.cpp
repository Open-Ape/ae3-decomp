// std::__copy(first, last, result, random_access_iterator_tag) for a 0x100-byte, 16-byte aligned class
// (GCC 3.2 libstdc++ shape), placeholder names.
#include "common.h"

struct T {
    u64 v[32] __attribute__((aligned(16)));
};

extern "C" T *func_00580204(T *first, T *last, T *result)
{
    for (int n = last - first; n > 0; --n) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}
