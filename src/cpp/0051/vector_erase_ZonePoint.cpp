#include "record_iterator.h"
using namespace record_range;
struct Record16 {
    s128 fields[1];
};
typedef Record16 Element;
typedef Iterator<Element> Iter;
extern "C" Record16 *vector_moveDown_ZonePoint(const Record16 *, const Record16 *, Record16 *, int);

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

/* Removes a range from the list of points that wake zones and moves the rest down. */
extern "C" Iter vector_erase_ZonePoint(Vector *v, Iter first, Iter last)
{
    Iter tail(vector_moveDown_ZonePoint(last.base(), v->finish, first.base(), 0));
    destroy(tail, v->end());
    v->finish -= last - first;
    return first;
}
