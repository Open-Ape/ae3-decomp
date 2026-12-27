#include "common.h"

struct T;
struct Iter;
extern "C" void deque_copyIterator_SoundBdRequest(Iter *a, const Iter *b) throw();
struct Iter {
    T **cur, **first, **last, ***node;
    Iter() {}
    Iter(const Iter &o) { deque_copyIterator_SoundBdRequest(this, &o); }
};

struct DeleteObject {};
extern "C" void deque_deleteAll_SoundBdRequest(Iter &first, Iter &last, DeleteObject f) throw();

struct true_type {};
inline void destroy_aux(Iter, Iter, true_type) {}
inline void destroy(Iter first, Iter last) { destroy_aux(first, last, true_type()); }

struct DequeBase;
extern "C" void deque_destruct_base_SoundBdRequest(DequeBase *b) throw();
struct DequeBase {
    T ***map;
    s32 map_size;
    Iter start;
    Iter finish;
    ~DequeBase() { deque_destruct_base_SoundBdRequest(this); }
};
struct Deque : DequeBase {
    Iter begin() { return start; }
    Iter end() { return finish; }
    ~Deque() { destroy(start, finish); }
};

extern "C" void operator_delete(void *p) throw();
inline void operator delete(void *p) throw() { operator_delete(p); }

struct Holder { Deque *d; };

/* Deletes the requests that still wait and their queue when the sound system ends. */
extern "C" void SoundBdLoader_destruct(Holder *h)
{
    Deque *d = h->d;
    if (d) {
        {
            Iter b = d->begin();
            Iter e = d->end();
            deque_deleteAll_SoundBdRequest(b, e, DeleteObject());
        }
        delete d;
    }
}
