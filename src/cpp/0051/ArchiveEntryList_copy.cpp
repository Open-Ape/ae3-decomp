#include "record_iterator.h"
using namespace record_range;

struct Pair {
    Quadwords<2> words;
    int a, b;
    Pair(const Pair &p) : words(p.words), a(p.a), b(p.b) {}
};

extern "C" Iterator<Pair> ArchiveEntryList_copy(Iterator<Pair> first, Iterator<Pair> end, Iterator<Pair> dest, NonTrivialCopy) {
    Pair *out = dest.base();
    for (; first != end; ++first, ++out)
        construct(out, *first);
    return Iterator<Pair>(out);
}
