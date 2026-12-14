#include "record_iterator.h"

// The vtables are supplied by the original object files.
#pragma interface

struct RecordLanes00510FE0 { unsigned lanes[4]; } __attribute__((aligned(16)));
struct RecordWords0051C52C { unsigned lanes[4]; } __attribute__((aligned(16)));

struct Previous {};

struct RecordBase0051C52C {
    RecordLanes00510FE0 first, second;
    RecordWords0051C52C third;
    bool flag;
    void *value;
    RecordBase0051C52C &operator=(const RecordBase0051C52C &) throw();
    // Copies the element before `end`; EE GCC then addresses the source from the new element.
    template <class Record>
    RecordBase0051C52C(const Record *end, Previous)
        : first(end[-1].first), second(end[-1].second), third(end[-1].third), flag(end[-1].flag),
          value(end[-1].value) {}
    virtual ~RecordBase0051C52C() {}
};

struct Record0051A980 : RecordBase0051C52C {
    RecordWords0051C52C extra;
    // Retail copies the saved element member by member and calls the base assignment only in the shift loop.
    void assign(const Record0051A980 &src) {
        first = src.first;
        second = src.second;
        third = src.third;
        flag = src.flag;
        value = src.value;
        extra = src.extra;
    }
    Record0051A980(const Record0051A980 *end, Previous tag) : RecordBase0051C52C(end, tag), extra(end[-1].extra) {}
};

typedef Record0051A980 Element;

extern "C" void *func_0036EDAC(unsigned int, const char *, const char *);
extern "C" int func_0036EDE8(void *);
extern char D_006EDCE8[];
extern char D_006EDCF8[];

using namespace record_range;
typedef unsigned int size_t;
typedef int ptrdiff_t;
typedef Iterator<Element> Iter;
extern "C" Iter func_0051BF70(Iter, Iter, Iter, NonTrivialCopy) throw();

namespace {
inline Element *shift_backward(Element *first, Element *last, Element *result) {
    for (ptrdiff_t count = last - first; count > 0; --count) {
        *--result = *--last;
    }
    return result;
}
inline Iter copy_backward(Iter first, Iter last, Iter result) {
    return Iter(shift_backward(first.base(), last.base(), result.base()));
}
inline void destroy(Element *p) { p->~Element(); }
inline void destroy_elements(Iter first, Iter last, NonTrivialCopy) {
    for (; first != last; ++first) destroy(&*first);
}
inline void destroy(Iter first, Iter last) {
    destroy_elements(first, last, NonTrivialCopy());
}

struct Vector {
    struct {} allocator; // The first pointer is at offset 4 in game-allocated vectors.
    Element *start;
    Element *finish;
    Element *limit;
    Element *allocate(size_t n) {
        return static_cast<Element *>(func_0036EDAC(n * sizeof(Element), D_006EDCE8, D_006EDCF8));
    }
    void deallocate(Element *p, size_t) {
        if (p) func_0036EDE8(p);
    }
    size_t size() const { return size_t(finish - start); }
    Iter begin() { return Iter(start); }
    Iter end() { return Iter(finish); }
};
}

extern "C" void func_0051A980(Vector *v, Iter position, const Element &value) {
    if (v->finish != v->limit) {
        new (v->finish) Element(v->finish, Previous());
        ++v->finish;
        Element saved = value;
        copy_backward(position, Iter(v->finish - 2), Iter(v->finish - 1));
        position.base()->assign(saved);
    } else {
        const size_t old_size = v->size();
        const size_t capacity = old_size != 0 ? 2 * old_size : 1;
        Iter start(v->allocate(capacity));
        Iter finish(start);
        try {
            finish = func_0051BF70(Iter(v->start), position, start, NonTrivialCopy());
            construct(finish.base(), value);
            ++finish;
            finish = func_0051BF70(position, Iter(v->finish), finish, NonTrivialCopy());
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
