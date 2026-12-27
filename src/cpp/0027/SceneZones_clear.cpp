#include "common.h"

struct Elem { s32 w[4]; };

inline void destroy(Elem *) {}

struct false_type {};
struct Iter {
    Elem *cur;
    Iter() {}
    explicit Iter(Elem *const &p) : cur(p) {}
    Elem &operator*() const { return *cur; }
    Iter &operator++() { ++cur; return *this; }
    Elem *const &base() const { return cur; }
};
inline bool operator!=(const Iter &a, const Iter &b) { return a.base() != b.base(); }
inline int operator-(const Iter &a, const Iter &b) { return a.base() - b.base(); }

template <class I> inline void destroy_aux(I first, I last, false_type)
{
    for (; first != last; ++first) destroy(&*first);
}
template <class I> inline void destroy_range(I first, I last)
{
    destroy_aux(first, last, false_type());
}
template <class T> inline T *copy_ptr(T *first, T *last, T *out)
{
    for (int n = last - first; n > 0; --n) { *out = *first; ++first; ++out; }
    return out;
}
inline Iter copy_range(Iter first, Iter last, Iter out)
{
    return Iter(copy_ptr(first.base(), last.base(), out.base()));
}

struct Vec {
    Elem *start, *finish, *eos;
    Iter begin() { return Iter(start); }
    Iter end() { return Iter(finish); }
    void erase(Iter first, Iter last)
    {
        Iter i(copy_range(last, end(), first));
        destroy_range(i, end());
        finish = finish - (last - first);
    }
    void clear() { erase(begin(), end()); }
};

extern "C" void *memmove(void *, const void *, u32);
struct Block;
struct Heap {
    s32 count, size;
    Block *list;
};

extern "C" void MemoryPool_free(Heap *, u32);

/* Inferred from the two ranges followed by the heap at offset 0x18. */
struct Handles {
    u32 *start, *finish, *capacity;
};

struct Obj {
    Vec rows;
    Handles handles;
    Heap heap;
};

/* Removes all zones and points of a scene; nobody calls it. */
extern "C" void SceneZones_clear(Obj **p)
{
    Obj *self = *p;
    u32 i = 0;
    int count;
    u32 *first, *last;

check:
    first = self->handles.start;
    last = self->handles.finish;
    if (i < (u32)(last - first))
        goto visit;

    /* matching device: keep the first address across both range erases. */
    asm("" : "+r"(first));
    self->rows.clear();
    /* Erasing all handles leaves an empty tail for the range copy. */
    memmove(first, last, 0);
    count = last - first;
    /* matching device: retain the handle count in elements before scaling back to bytes. */
    asm("" : "+r"(count));
    self->handles.finish -= count;
    return;

visit:
    MemoryPool_free(&self->heap, *(u32 *)((u8 *)first + (i++ << 2)));
    goto check;
}
