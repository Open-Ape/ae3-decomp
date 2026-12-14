#include "record_iterator.h"
using namespace record_range;
typedef s32 Element;
typedef Iterator<Element> Iter;
extern "C" s32 *func_004CBF4C(s32 *, s32 *, s32 *, int);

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

extern "C" Iter func_004CBEB8(Vector *v, Iter first, Iter last)
{
    Iter tail(func_004CBF4C(last.base(), v->finish, first.base(), 0));
    destroy(tail, v->end());
    v->finish -= last - first;
    return first;
}
