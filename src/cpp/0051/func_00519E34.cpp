#include "record_iterator.h"
using namespace record_range;
struct Record16 {
    s128 fields[1];
};
typedef Record16 Element;
typedef Iterator<Element> Iter;
extern "C" Record16 *func_00519EC8(const Record16 *, const Record16 *, Record16 *, int);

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

extern "C" Iter func_00519E34(Vector *v, Iter first, Iter last)
{
    Iter tail(func_00519EC8(last.base(), v->finish, first.base(), 0));
    destroy(tail, v->end());
    v->finish -= last - first;
    return first;
}
