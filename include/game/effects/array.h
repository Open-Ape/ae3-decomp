#ifndef GAME_EFFECTS_ARRAY_H
#define GAME_EFFECTS_ARRAY_H

/*
 * std::vector of the compiler's own library (GCC 3.2, bits/stl_vector.h), as far as the parameters use it, with plain names. As
 * for list.h: the small steps are those of the library, because the compiler counts them when it decides what to put in place.
 */

#include "game/effects/list.h"

extern "C" void *memmove(void *, const void *, __SIZE_TYPE__);

template <class T> struct ArrayIterator {
    T *current;

    ArrayIterator() : current(0) {}
    explicit ArrayIterator(T *const &at) : current(at) {}
    T *const &base() const { return current; }
    T &operator*() const { return *current; }
    ArrayIterator &operator++() { ++current; return *this; }
};
template <class T> inline bool operator!=(const ArrayIterator<T> &a, const ArrayIterator<T> &b) { return a.base() != b.base(); }
template <class T> inline s32 operator-(const ArrayIterator<T> &a, const ArrayIterator<T> &b) { return a.base() - b.base(); }

/* The values from first up to last are copied to another place; the answer is the end of the copy (or, backwards, its start). */
template <class T> inline T *copyValues(const T *first, const T *last, T *to)
{
    memmove(to, first, sizeof(T) * (last - first));
    return to + (last - first);
}
template <class T> inline T *copyValuesBackward(const T *first, const T *last, T *toEnd)
{
    const s32 count = last - first;
    memmove(toEnd - count, first, sizeof(T) * count);
    return toEnd - count;
}
template <class T> inline ArrayIterator<T> copyRange(ArrayIterator<T> first, ArrayIterator<T> last, ArrayIterator<T> to)
{
    return ArrayIterator<T>(copyValues(first.base(), last.base(), to.base()));
}
template <class T>
inline ArrayIterator<T> copyRangeBackward(ArrayIterator<T> first, ArrayIterator<T> last, ArrayIterator<T> toEnd)
{
    return ArrayIterator<T>(copyValuesBackward(first.base(), last.base(), toEnd.base()));
}

template <class T> struct Array {
    typedef ArrayIterator<T> iterator;

    T *first;                   /* 0x00 */
    T *last;                    /* 0x04: behind the last value */
    T *memoryEnd;               /* 0x08 */

    Array(const ListAllocator &allocator = ListAllocator());
    ~Array();

    iterator begin() { return iterator(first); }
    iterator end() { return iterator(last); }
    u32 size() const { return u32(last - first); }
    void push_back(const T &value)
    {
        if (last != memoryEnd) {
            new (last) T(value);
            ++last;
        } else {
            insertAt(end(), value);
        }
    }
    /* Makes room at the position; if the memory is full, everything moves to a block twice as large. */
    void insertAt(iterator position, const T &value);
    iterator erase(iterator from, iterator to);
    void clear() { erase(begin(), end()); }
};

template <class T> inline Array<T>::Array(const ListAllocator &) : first(0), last(0), memoryEnd(0)
{
}

template <class T> Array<T>::~Array()
{
    NodeMemory<T>::deallocate(first, memoryEnd - first);
}

template <class T> inline typename Array<T>::iterator Array<T>::erase(iterator from, iterator to)
{
    iterator newEnd(copyRange(to, end(), from));
    last = last - (to - from);
    return from;
}

template <class T> void Array<T>::insertAt(iterator position, const T &value)
{
    if (last != memoryEnd) {
        new (last) T(*(last - 1));
        ++last;
        T copy = value;
        copyRangeBackward(position, iterator(last - 2), iterator(last - 1));
        *position = copy;
    } else {
        const u32 oldSize = size();
        const u32 newSize = oldSize != 0 ? 2 * oldSize : 1;
        iterator newFirst(NodeMemory<T>::allocate(newSize));
        iterator newLast(newFirst);
        newLast = copyRange(iterator(first), position, newFirst);
        new (newLast.base()) T(value);
        ++newLast;
        newLast = copyRange(position, iterator(last), newLast);
        NodeMemory<T>::deallocate(first, memoryEnd - first);
        first = newFirst.base();
        last = newLast.base();
        memoryEnd = newFirst.base() + newSize;
    }
}

#endif
