typedef struct { int a, b; } Pair;
// func_004FC0B4: std::__copy_backward(first, last, result, random_access_iterator_tag) for 8-byte elements
// (GCC 3.2 libstdc++ shape)
struct random_access_iterator_tag {};

extern "C" Pair *func_004FC0B4(Pair *__first, Pair *__last, Pair *__result, random_access_iterator_tag) {
    int __n;
    for (__n = __last - __first; __n > 0; --__n)
        *--__result = *--__last;
    return __result;
}
