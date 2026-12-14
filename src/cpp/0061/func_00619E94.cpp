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
extern "C" void func_004EBE68(vector *, iterator, size_t, const T &);

extern "C" void func_00619E94(vector *v, size_t n, const T &value)
{
    if (n < v->size())
        v->erase(iterator(v->start + n), v->end());
    else
        func_004EBE68(v, v->end(), n - v->size(), value);
}
