#include "record_iterator.h"
using namespace record_range;
struct Record64 {
    s128 fields[4];
};
typedef Record64 Element;
typedef Iterator<Element> Iter;
extern "C" Record64 *func_005E8160(const Record64 *, const Record64 *, Record64 *, int);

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

extern "C" Iter func_005E80CC(Vector *v, Iter first, Iter last)
{
    Iter tail(func_005E8160(last.base(), v->finish, first.base(), 0));
    destroy(tail, v->end());
    v->finish -= last - first;
    return first;
}
