// std::__reverse on a char string (random access iterators kept in memory).
#include "common.h"

struct iterator {
    char *_M_current;
    iterator(char *p) : _M_current(p) {}
    char &operator*() const { return *_M_current; }
    iterator &operator--() { --_M_current; return *this; }
    iterator operator++(int) { return iterator(_M_current++); }
};

inline bool operator<(const iterator &a, const iterator &b) { return a._M_current < b._M_current; }

inline void iter_swap(iterator a, iterator b)
{
    char tmp = *a;
    *a = *b;
    *b = tmp;
}

extern "C" void func_004CFDB4(iterator first, iterator last)
{
    while (first < last) {
        iter_swap(first++, --last);
    }
}
