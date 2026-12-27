#include "record_iterator.h"
using namespace record_range;
struct Elem80 {
    s128 fields[5];
};
typedef Elem80 Element;
typedef Iterator<Element> Iter;
extern "C" Elem80 *vector_moveDown_LightParam(Elem80 *, Elem80 *, Elem80 *, int);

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

/* Library code: removes a range of light settings and moves the ones behind it down. */
extern "C" Iter vector_erase_LightParam(Vector *v, Iter first, Iter last)
{
    Iter tail(vector_moveDown_LightParam(last.base(), v->finish, first.base(), 0));
    destroy(tail, v->end());
    v->finish -= last - first;
    return first;
}
