#include "record_iterator.h"
using namespace record_range;

struct Pair {
    Quadwords<2> words;
    int a, b;
    Pair(const Pair &p) : words(p.words), a(p.a), b(p.b) {}
};

extern "C" Pair *func_005159A8(Iterator<Pair> first, Iterator<Pair> end, Pair *out, NonTrivialCopy) {
    for (; first != end; ++first, ++out)
        construct(out, *first);
    return out;
}
