#include "record_iterator.h"
using namespace record_range;
struct Elem80 {
    s128 fields[5];
};
typedef Elem80 Element;
typedef Iterator<Element> Iter;
extern "C" Elem80 *func_005E82AC(Elem80 *, Elem80 *, Elem80 *, int);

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

extern "C" Iter func_005E8218(Vector *v, Iter first, Iter last)
{
    Iter tail(func_005E82AC(last.base(), v->finish, first.base(), 0));
    destroy(tail, v->end());
    v->finish -= last - first;
    return first;
}
