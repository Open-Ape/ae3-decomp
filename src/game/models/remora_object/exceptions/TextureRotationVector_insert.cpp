/*
 * std::vector::_M_insert_aux for the list of turned textures of a model (LayerChange in remora_object.cpp).
 * It matches only with exceptions.
 */
#include "record_iterator.h"

struct Previous {};

struct Element {
    record_range::Quadwords<2> material;
    int layer, target, original;
    record_range::SingleQuadword values;
    Element(const Element &o) : material(o.material), layer(o.layer), target(o.target), original(o.original), values(o.values) {}
    // matching device: copies the element before `end`; the compiler then addresses the source from the new element.
    Element(const Element *end, Previous)
        : material(end[-1].material), layer(end[-1].layer), target(end[-1].target), original(end[-1].original),
          values(end[-1].values) {}
};

// GCC 3.2 vector insertion, instantiated for the record type and retail helper names in each translation unit.
using namespace record_range;
typedef unsigned int size_t;
typedef int ptrdiff_t;
typedef Iterator<Element> Iter;
extern "C" void *malloc(size_t);
extern "C" void free(void *);
extern "C" void *malloc_alloc_oom_malloc(size_t);

extern "C" Element *TextureRotation_moveUp(Element *, Element *, Element *, RandomAccess) throw();
extern "C" Element *TextureRotation_copyRange(Iter, Iter, Element *, NonTrivialCopy) throw();

namespace {
inline Iter copy_backward(Iter first, Iter last, Iter dest) {
    return Iter(TextureRotation_moveUp(first.base(), last.base(), dest.base(), RandomAccess()));
}
inline Iter copy_range(Iter first, Iter last, Iter dest) {
    return Iter(TextureRotation_copyRange(first, last, dest.base(), NonTrivialCopy()));
}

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
    Element *start;
    Element *finish;
    Element *limit;
    Element *allocate(size_t n) {
        return RecordAllocator<Element>::allocate(n);
    }
    void deallocate(Element *p, size_t n) {
        RecordAllocator<Element>::deallocate(p, n);
    }
    size_t size() const { return size_t(finish - start); }
    Iter begin() { return Iter(start); }
    Iter end() { return Iter(finish); }
};
}

extern "C" void TextureRotationVector_insert(Vector *v, Iter position, const Element &value) {
    if (v->finish != v->limit) {
        new (v->finish) Element(v->finish, Previous());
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
            finish = copy_range(Iter(v->start), position, start);
            construct(finish.base(), value);
            ++finish;
            finish = copy_range(position, Iter(v->finish), finish);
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
