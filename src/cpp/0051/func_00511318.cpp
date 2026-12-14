#include "record_iterator.h"
using namespace record_range;
struct Pair {
    float x, y;
    Quadwords<3> words;
    Pair(const Pair &p) : x(p.x), y(p.y), words(p.words) {}
};

extern "C" Iterator<Pair> func_00511318(Iterator<Pair> first, Iterator<Pair> last, Iterator<Pair> dest, NonTrivialCopy) {
    Pair *out = dest.base();
    for (; first != last; ++first, ++out)
        construct(out, *first);
    return Iterator<Pair>(out);
}
