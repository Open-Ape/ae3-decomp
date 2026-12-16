#include "common.h"
typedef unsigned int size_t;
extern "C" void *memmove(void *, const void *, size_t);

struct Item { virtual ~Item(); };
extern "C" s32 func_0027E470(Item *, void *);

template <class T>
inline T *__copy_trivial(const T *first, const T *last, T *result)
{
    memmove(result, first, sizeof(T) * (last - first));
    return result + (last - first);
}

template <typename _Iterator>
class __normal_iterator {
protected:
    _Iterator _M_current;
public:
    __normal_iterator() {}
    explicit __normal_iterator(const _Iterator &__i) : _M_current(__i) {}
    const _Iterator &base() const { return _M_current; }
    Item *&operator*() const { return *_M_current; }
    __normal_iterator &operator++() { ++_M_current; return *this; }
    __normal_iterator operator+(const int &__n) const { return __normal_iterator(_M_current + __n); }
};
template <typename _I>
inline bool operator!=(const __normal_iterator<_I> &a, const __normal_iterator<_I> &b) { return a.base() != b.base(); }

typedef __normal_iterator<Item **> iterator;

inline iterator copy(iterator first, iterator last, iterator result)
{
    return iterator(__copy_trivial<Item *>(first.base(), last.base(), result.base()));
}

struct Vec {
    Item **_M_start;
    Item **_M_finish;
    Item **_M_end_of_storage;
    iterator begin() { return iterator(_M_start); }
    iterator end() { return iterator(_M_finish); }
    iterator erase(iterator pos)
    {
        if (pos + 1 != end())
            copy(pos + 1, end(), pos);
        --_M_finish;
        return pos;
    }
};

struct Obj {
    void *owner;
    Vec items;
};

extern "C" void func_0027ED78(Obj *self, s32 key)
{
    /* matching device: the first iterator reuses the incoming object register. */
    register Item **first asm("a0") = self->items._M_start;
    /* matching device: retain the first item pointer across the iterator setup. */
    __asm__("" : "+r"(first));
    Item **base = first;
    /* matching device: finish the preceding accesses here. */
    __asm__ volatile("" : : : "memory");
    iterator it(base);
    while (it != self->items.end()) {
        if (func_0027E470(*it, self->owner) == key) {
            delete *it;
            if (it + 1 != self->items.end())
                copy(it + 1, self->items.end(), it);
            --self->items._M_finish;
        } else {
            ++it;
        }
    }
}
