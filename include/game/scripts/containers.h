#ifndef GAME_SCRIPTS_CONTAINERS_H
#define GAME_SCRIPTS_CONTAINERS_H

/*
 * The parts of vector and list of the C++ standard library (GCC 3.2) that the demos use, written as plain templates. The game
 * has them from <vector> and <list>.
 *
 * Vector<T>        three pointers; its memory comes from malloc. The demos keep their objects in vectors of pointers.
 * GameVector<T>    the same with the game's own allocator (MotstreamAlloc), which takes four bytes in front.
 * TimeList<T>      a list whose entries end with a time in seconds.
 */

#include "common.h"

inline void *operator new(unsigned int, void *place) throw() { return place; }

extern "C" {
void *malloc(u32 size);
void free(void *memory);
void *memmove(void *to, const void *from, u32 size);
void *malloc_alloc_oom_malloc(u32 size);      /* malloc after an error: calls the handler and tries again */
void *malloc_alloc_allocate(u32 size);      /* the same allocation as a function */
}

/* The iterator of a vector. It is a class of its own, so that it lies on the stack as retail has it. */
template <class T>
class Iterator {
    T *current;
public:
    Iterator() : current(0) {}
    explicit Iterator(T *const &place) : current(place) {}
    T *const &base() const { return current; }
    T &operator*() const { return *current; }
    T *operator->() const { return current; }
    Iterator &operator++() { ++current; return *this; }
    Iterator operator+(const s32 &count) const { return Iterator(current + count); }
};
template <class T>
inline bool operator==(const Iterator<T> &a, const Iterator<T> &b) { return a.base() == b.base(); }
template <class T>
inline bool operator!=(const Iterator<T> &a, const Iterator<T> &b) { return !(a == b); }

struct NewElements {};              /* tag: the target has no objects yet */

template <class T>
inline void construct(T *place, const T &value) { new (place) T(value); }

inline void *allocateBytes(u32 size)
{
    void *memory = malloc(size);
    if (memory == 0)
        memory = malloc_alloc_oom_malloc(size);
    return memory;
}

template <class T>
struct Vector {
    T *first, *last, *limit;

    Iterator<T> begin() { return Iterator<T>(first); }
    Iterator<T> end() { return Iterator<T>(last); }
    u32 size() const { return u32(last - first); }
};

template <class T>
struct GameVector {
    u8 allocator[4];
    T *first, *last, *limit;

    Iterator<T> begin() { return Iterator<T>(first); }
    Iterator<T> end() { return Iterator<T>(last); }
    u32 size() const { return u32(last - first); }
    bool empty() { return begin() == end(); }

    Iterator<T> erase(Iterator<T> place)
    {
        if (place + 1 != end())
            copyDown(place + 1, end(), place);
        --last;
        return place;
    }
    static inline Iterator<T> copyDown(Iterator<T> from, Iterator<T> end, Iterator<T> to)
    {
        return Iterator<T>(copyElements(from.base(), end.base(), to.base()));
    }
    template <class Input, class Output>
    static inline Output copyElements(Input from, Input end, Output to)
    {
        for (s32 count = end - from; count > 0; --count) {
            *to = *from;
            ++from;
            ++to;
        }
        return to;
    }
};

/* An entry of a list; the entry without a value is the end. */
struct ListLink {
    ListLink *next, *previous;
};

template <class T>
struct ListNode : ListLink {
    T key;
};

template <class T>
struct ListIterator {
    ListLink *link;

    ListIterator(ListLink *place) : link(place) {}
    ListIterator(const ListIterator &other) : link(other.link) {}
    ListIterator &operator++() { link = link->next; return *this; }
    ListIterator operator++(int)
    {
        ListIterator before = *this;
        link = link->next;
        return before;
    }
    bool operator==(const ListIterator &other) const { return link == other.link; }
    bool operator!=(const ListIterator &other) const { return link != other.link; }
    T &operator*() const { return ((ListNode<T> *)link)->key; }
    T *operator->() const { return &((ListNode<T> *)link)->key; }
};

/* The same place without a copy constructor, so that the compiler can keep it in a register. */
template <class T>
struct ListCursor {
    ListLink *link;

    explicit ListCursor(ListLink *place) : link(place) {}
    ListNode<T> *entry() const { return (ListNode<T> *)link; }
    ListCursor &operator++() { link = link->next; return *this; }
    bool operator!=(const ListCursor &other) const { return link != other.link; }
    T *operator->() const { return &((ListNode<T> *)link)->key; }
};

template <class T>
struct TimeList {
    ListNode<T> *root;

    ListNode<T> *first() const { return (ListNode<T> *)root->next; }
    ListIterator<T> begin() { return ListIterator<T>(root->next); }
    ListIterator<T> end() { return ListIterator<T>(root); }
    ListCursor<T> firstKey() { return ListCursor<T>(root->next); }
    ListCursor<T> endKey() { return ListCursor<T>(root); }
    ListIterator<T> erase(ListIterator<T> place)
    {
        ListLink *link = place.link;
        ListLink *next = link->next;
        ListLink *previous = link->previous;
        previous->next = next;
        next->previous = previous;
        free(link);
        return ListIterator<T>(next);
    }
    ListIterator<T> insert(ListIterator<T> place, const T &value)
    {
        ListNode<T> *node = (ListNode<T> *)allocateBytes(sizeof(ListNode<T>));
        construct(&node->key, value);
        node->next = place.link;
        node->previous = place.link->previous;
        place.link->previous->next = node;
        place.link->previous = node;
        return ListIterator<T>(node);
    }
    void append(const T &value) { insert(end(), value); }
    /* Erases the keys that are over: all whose successor has begun at the time. */
    inline void dropOld(f32 time)
    {
        ListIterator<T> key = begin();
        while (key != end()) {
            ListIterator<T> next = key;
            next++;
            if (next == end())
                return;
            if (!(next->time <= time))
                return;
            key = erase(key);
        }
    }
};

template <class T>
inline T *moveElements(const T *from, const T *end, T *to)
{
    memmove(to, from, sizeof(T) * (end - from));
    return to + (end - from);
}
template <class T>
inline Iterator<T> movePointers(Iterator<T> from, Iterator<T> end, Iterator<T> to)
{
    return Iterator<T>(moveElements(from.base(), end.base(), to.base()));
}

template <class T>
inline T *moveElementsUp(const T *from, const T *end, T *toEnd)
{
    const s32 count = end - from;
    memmove(toEnd - count, from, sizeof(T) * count);
    return toEnd - count;
}
template <class T>
inline Iterator<T> movePointersUp(Iterator<T> from, Iterator<T> end, Iterator<T> toEnd)
{
    return Iterator<T>(moveElementsUp(from.base(), end.base(), toEnd.base()));
}

template <class T>
inline void freePointers(T *memory, u32 count)
{
    if (count != 0)
        free(memory);
}

/*
 * The function that moves the end of a vector of pointers up by one and inserts a value; it takes twice the memory when the
 * vector is full.
 * matching device: a macro, because a template that another function takes in reads the end of the vector once more.
 */
#define DEFINE_INSERT(NAME, POINTER)                                                                      \
void NAME(Vector<POINTER> *vector, Iterator<POINTER> place, POINTER const &value)                         \
{                                                                                                         \
    typedef POINTER Pointer;                                                                              \
    if (vector->last != vector->limit) {                                                                  \
        new (vector->last) Pointer(*(vector->last - 1));                                                  \
        ++vector->last;                                                                                   \
        Pointer copy = value;                                                                             \
        movePointersUp(place, Iterator<Pointer>(vector->last - 2), Iterator<Pointer>(vector->last - 1));  \
        *place.base() = copy;                                                                             \
    } else {                                                                                              \
        u32 oldSize = vector->size();                                                                     \
        u32 newSize = oldSize != 0 ? 2 * oldSize : 1;                                                     \
        Iterator<Pointer> start(newSize == 0 ? 0 : (Pointer *)allocateBytes(newSize * sizeof(Pointer)));  \
        Iterator<Pointer> finish(start);                                                                  \
        finish = movePointers(Iterator<Pointer>(vector->first), place, start);                            \
        new (finish.base()) Pointer(value);                                                               \
        ++finish;                                                                                         \
        finish = movePointers(place, Iterator<Pointer>(vector->last), finish);                            \
        freePointers(vector->first, vector->limit - vector->first);                                       \
        vector->first = start.base();                                                                     \
        vector->last = finish.base();                                                                     \
        vector->limit = start.base() + newSize;                                                           \
    }                                                                                                     \
}

#endif
