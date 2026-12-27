// GCC 3.2 vector insertion, instantiated for the record type and retail helper names in each translation unit.
#include "record_iterator.h"
using namespace record_range;
typedef unsigned int size_t;
typedef int ptrdiff_t;
typedef Iterator<Element> Iter;
extern "C" void *malloc(size_t);
extern "C" void free(void *);
extern "C" void *malloc_alloc_oom_malloc(size_t);

#ifdef COPY_BACKWARD
extern "C" Element *COPY_BACKWARD(Element *, Element *, Element *, RandomAccess) throw();
extern "C" Element *COPY_UNINITIALIZED(Iter, Iter, Element *, NonTrivialCopy) throw();
#else
extern "C" Iter COPY_UNINITIALIZED(Iter, Iter, Iter, NonTrivialCopy) throw();
#endif
#ifdef RELEASE_STORAGE
extern "C" void RELEASE_STORAGE(Element *, size_t);
#endif

namespace {
#ifdef COPY_BACKWARD
inline Iter copy_backward(Iter first, Iter last, Iter dest) {
    return Iter(COPY_BACKWARD(first.base(), last.base(), dest.base(), RandomAccess()));
}
inline Iter copy_range(Iter first, Iter last, Iter dest) {
    return Iter(COPY_UNINITIALIZED(first, last, dest.base(), NonTrivialCopy()));
}
#define COPY_RANGE(first, last, dest) copy_range(first, last, dest)
#else
#define COPY_RANGE(first, last, dest) COPY_UNINITIALIZED(first, last, dest, NonTrivialCopy())
inline Element *shift_backward(Element *first, Element *last, Element *result) {
    for (ptrdiff_t count = last - first; count > 0; --count)
        *--result = *--last;
    return result;
}
inline Iter copy_backward(Iter first, Iter last, Iter result) {
    return Iter(shift_backward(first.base(), last.base(), result.base()));
}

#endif

inline void destroy(Element *p) { p->~Element(); }
inline void destroy_elements(Iter first, Iter last, NonTrivialCopy) {
    for (; first != last; ++first) destroy(&*first);
}
inline void destroy(Iter first, Iter last) {
    destroy_elements(first, last, NonTrivialCopy());
}

struct Heap {
    static void *allocate(size_t count) {
        void *result = malloc(count);
        if (!result) result = malloc_alloc_oom_malloc(count);
        return result;
    }
    static void deallocate(void *p, size_t) { free(p); }
};
template <class Type>
struct RecordAllocator {
    static Type *allocate(size_t count) {
        return count ? static_cast<Type *>(Heap::allocate(count * sizeof(Type))) : 0;
    }
    static void deallocate(Type *p, size_t count) {
        if (count) Heap::deallocate(p, count * sizeof(Type));
    }
};

struct Vector {
#ifdef GAME_ALLOCATOR
    struct {} allocator; // The first pointer is at offset 4 in game-allocated vectors.
#endif
    Element *start;
    Element *finish;
    Element *limit;
    Element *allocate(size_t n) {
#ifdef GAME_ALLOCATOR
        return static_cast<Element *>(MemoryManager_allocate(n * sizeof(Element), ALLOC_FILE, ALLOC_FUNCTION));
#else
        return RecordAllocator<Element>::allocate(n);
#endif
    }
    void deallocate(Element *p, size_t n) {
#ifdef GAME_ALLOCATOR
        if (p) MemoryManager_free(p);
#elif defined(RELEASE_STORAGE)
        RELEASE_STORAGE(p, n);
#else
        RecordAllocator<Element>::deallocate(p, n);
#endif
    }
    size_t size() const { return size_t(finish - start); }
    Iter begin() { return Iter(start); }
    Iter end() { return Iter(finish); }
};
}

extern "C" void VECTOR_INSERT(Vector *v, Iter position, const Element &value) {
    if (v->finish != v->limit) {
#ifdef INDEXED_LAST
        // EE GCC groups the loads differently when the last element is indexed directly.
        new (v->finish) Element(v->finish[-1]);
#else
        construct(v->finish, *(v->finish - 1));
#endif
        ++v->finish;
        Element saved = value;
        copy_backward(position, Iter(v->finish - 2), Iter(v->finish - 1));
        *position.base() = saved;
    } else {
        const size_t old_size = v->size();
        const size_t capacity = old_size != 0 ? 2 * old_size : 1;
        Iter start(v->allocate(capacity));
        Iter finish(start);
        try {
            finish = COPY_RANGE(Iter(v->start), position, start);
            construct(finish.base(), value);
            ++finish;
            finish = COPY_RANGE(position, Iter(v->finish), finish);
        } catch (...) {
            destroy(start, finish);
            v->deallocate(start.base(), capacity);
            throw;
        }
        destroy(v->begin(), v->end());
        v->deallocate(v->start, v->limit - v->start);
        v->start = start.base();
        v->finish = finish.base();
        v->limit = start.base() + capacity;
    }
}
