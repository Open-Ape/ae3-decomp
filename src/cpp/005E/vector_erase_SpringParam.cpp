#include "record_iterator.h"
using namespace record_range;
struct Record96 {
    s128 fields[6];
};
typedef Record96 Element;
typedef Iterator<Element> Iter;
extern "C" Record96 *vector_moveDown_SpringParam(const Record96 *, const Record96 *, Record96 *, int);

struct Vector {
    Element *start;
    Element *finish;
    Element *capacity;
    Iter end() { return Iter(finish); }
};

inline int operator-(const Iter &a, const Iter &b) { return a.base() - b.base(); }

inline void destroy(Iter first, Iter last)
{
    for (; first != last; ++first)
        (*first).~Element();
}

/* Library code: removes a range of spring settings and moves the ones behind it down. */
extern "C" Iter vector_erase_SpringParam(Vector *v, Iter first, Iter last)
{
    Iter tail(vector_moveDown_SpringParam(last.base(), v->finish, first.base(), 0));
    destroy(tail, v->end());
    v->finish -= last - first;
    return first;
}
