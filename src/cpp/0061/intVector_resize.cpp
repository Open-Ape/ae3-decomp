#include "common.h"

typedef unsigned int size_t;
typedef int T;
extern "C" void *memmove(void *, const void *, size_t);

struct iterator {
    T *ptr;
    explicit iterator(T *p) : ptr(p) {}
};
inline int operator-(const iterator &a, const iterator &b)
{
    return a.ptr - b.ptr;
}

struct vector {
    T *start, *finish, *capacity;
    size_t size() { return finish - start; }
    iterator end() { return iterator(finish); }
    void erase(iterator first, iterator last) {
        memmove(first.ptr, last.ptr, sizeof(T) * (finish - last.ptr));
        finish -= last - first;
    }
};
extern "C" void intVector_insertCopies(vector *, iterator, size_t, const T &);

/* Changes the number of integers in a vector, discarding trailing elements or filling new positions with copies of the
 * supplied value. */
extern "C" void intVector_resize(vector *v, size_t n, const T &value)
{
    if (n < v->size())
        v->erase(iterator(v->start + n), v->end());
    else
        intVector_insertCopies(v, v->end(), n - v->size(), value);
}
