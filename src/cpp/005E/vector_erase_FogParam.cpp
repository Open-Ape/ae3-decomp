#include "record_iterator.h"
using namespace record_range;
struct Record64 {
    s128 fields[4];
};
typedef Record64 Element;
typedef Iterator<Element> Iter;
extern "C" Record64 *vector_moveDown_FogParam(const Record64 *, const Record64 *, Record64 *, int);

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

/* Library code: removes a range of fog settings and moves the ones behind it down. */
extern "C" Iter vector_erase_FogParam(Vector *v, Iter first, Iter last)
{
    Iter tail(vector_moveDown_FogParam(last.base(), v->finish, first.base(), 0));
    destroy(tail, v->end());
    v->finish -= last - first;
    return first;
}
