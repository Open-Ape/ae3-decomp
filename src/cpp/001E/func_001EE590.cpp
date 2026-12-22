/* Removes one entry from the pointer list. */
#include "common.h"

typedef unsigned int size_t;
extern "C" void *memmove(void *, const void *, size_t);

/* Vector of pointers with the iterator and erase of the GCC 3.2 C++ library, cut down to what is used here. */
struct Iterator {
    void **p;
    Iterator() : p(0) {}
    Iterator(void **const &q) : p(q) {}
    void *&operator*() const { return *p; }
    Iterator &operator++() { ++p; return *this; }
    Iterator operator+(const s32 &n) const { return Iterator(p + n); }
    void **const &base() const { return p; }
};
static inline bool operator!=(const Iterator &a, const Iterator &b) { return a.base() != b.base(); }
static inline void **copy(void **first, void **last, void **result)
{
    memmove(result, first, sizeof(void *) * (last - first));
    return result + (last - first);
}
struct Vector {
    void **first, **last, **limit;
    Iterator begin() { return Iterator(first); }
    Iterator end() { return Iterator(last); }
    Iterator erase(Iterator at)
    {
        if (at + 1 != end())
            copy((at + 1).base(), end().base(), at.base());
        --last;
        return at;
    }
};
extern "C" Vector D_0063F980;

extern "C" void func_001EE590(void *item)
{
    Iterator i;
    for (i = D_0063F980.begin(); i != D_0063F980.end(); ++i) {
        if (*i == item) {
            D_0063F980.erase(i);
            break;
        }
    }
}
