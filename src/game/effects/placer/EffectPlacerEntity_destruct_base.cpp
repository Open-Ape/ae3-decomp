/* The first copy of the destructor of EffectPlacerEntity (placer.cpp), for a class below it. Other than in the second copy
 * (EffectPlacerEntity_destruct.cpp) the compiler has put the emptying of the list in place, with all steps of
 * std::vector::erase. */
#include "common.h"

struct Handle;
extern "C" void EffectHandle_removeIfAlive(Handle *) throw();
extern "C" void EffectHandle_destruct(Handle *) throw();
extern "C" char EffectPlacerEntity_vtable[], Entity_vtable[];

struct Handle {
    s32 value;
    void end() { EffectHandle_removeIfAlive(this); }
};

inline void destroy(Handle *p) { EffectHandle_destruct(p); }

/* matching device: preserve the iterator temporaries of vector erase.
   Trivial element assignment lets the compiler share the end pointer. */
struct false_type {};
struct true_type {};
struct random_access_iterator_tag {};
struct HandleIterator {
    Handle *current;
    HandleIterator() : current(0) {}
    explicit HandleIterator(Handle *const &p) : current(p) {}
    Handle &operator*() const { return *current; }
    Handle *operator->() const { return current; }
    HandleIterator &operator++() { ++current; return *this; }
    HandleIterator operator++(int) { return HandleIterator(current++); }
    Handle *const &base() const { return current; }
};
inline bool operator!=(const HandleIterator &a, const HandleIterator &b) { return a.base() != b.base(); }
inline int operator-(const HandleIterator &a, const HandleIterator &b) { return a.base() - b.base(); }

template <class I> inline void destroy_aux(I first, I last, false_type)
{
    for (; first != last; ++first) destroy(&*first);
}
template <class I> inline void destroy_range(I first, I last)
{
    destroy_aux(first, last, false_type());
}
template <class I, class O> inline O copy_ra(I first, I last, O result, random_access_iterator_tag)
{
    for (int n = last - first; n > 0; --n) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}
template <class I, class O> inline O copy_aux2(I first, I last, O result, false_type)
{
    return copy_ra(first, last, result, random_access_iterator_tag());
}
template <class I, class O> inline O copy_aux(I first, I last, O result, Handle *)
{
    return copy_aux2(first, last, result, false_type());
}
template <class I> inline HandleIterator copy_ni2(I first, I last, HandleIterator result, true_type)
{
    return HandleIterator(copy_aux(first, last, result.base(), (Handle *)0));
}
inline HandleIterator copy_ni1(HandleIterator first, HandleIterator last, HandleIterator result, true_type)
{
    return copy_ni2(first.base(), last.base(), result, true_type());
}
inline HandleIterator copy_range(HandleIterator first, HandleIterator last, HandleIterator result)
{
    return copy_ni1(first, last, result, true_type());
}

struct HandleList {
    Handle *start, *finish, *limit;
    HandleIterator begin() { return HandleIterator(start); }
    HandleIterator end() { return HandleIterator(finish); }
    HandleIterator erase(HandleIterator first, HandleIterator last)
    {
        HandleIterator i(copy_range(last, end(), first));
        destroy_range(i, end());
        finish = finish - (last - first);
        return first;
    }
    void clear() { erase(begin(), end()); }
};

extern "C" HandleList placedEffects;

/* matching device: keep clear in its own inline call after iteration. */
static inline void makeEmpty(HandleList *v) { v->clear(); }

/* Ends the effects that still play and empties the list. */
extern "C" void EffectPlacerEntity_destruct_base(void **self)
{
    *self = EffectPlacerEntity_vtable;
    for (HandleIterator it = placedEffects.begin(); it != placedEffects.end(); it++) {
        it->end();
    }
    makeEmpty(&placedEffects);
    *self = Entity_vtable;
}
